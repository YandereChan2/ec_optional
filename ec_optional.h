#pragma once
#include <cassert>
#include <utility>
#include <memory>
#include <type_traits>
#include <optional>
#include <bit>
#include <array>
#include <exception>
#include <cstdint>
#include <algorithm>
#include <functional>
namespace Yc
{
    template<class T, class ErrorCode, ErrorCode no_error_value>
    class ec_optional;

    namespace details
    {
        template<class>
        struct is_ec_optional : std::false_type {};

        template<class T, class ErrorCode, ErrorCode no_error_value>
        struct is_ec_optional<ec_optional<T, ErrorCode, no_error_value>> : std::true_type {};

        // R 是否与本类型共享同一错误码类型与同一 no_error 哨兵。
        // and_then 要把旧错误码搬进 R，因此 R 必须与 *this 处于同一错误码空间。
        template<class R, class ErrorCode, ErrorCode no_error_value>
        struct same_error_space : std::false_type {};

        template<class U, class ErrorCode, ErrorCode no_error_value>
        struct same_error_space<ec_optional<U, ErrorCode, no_error_value>, ErrorCode, no_error_value>
            : std::true_type {};

        // 变换错误码类型时的目标信息：新的错误码类型，以及编译期求出的新 no_error 哨兵。
        //
        // 新哨兵定义为 Mapper{}(no_error)：错误码映射必须把「无错」映到「无错」，
        // 这样它才是带基点类型（pointed type）之间的映射，结果类型才有一个确定的哨兵。
        // 因为哨兵是模板实参（编译期常量），所以 Mapper 必须是无状态、可默认构造、
        // 且能在常量表达式中调用的函数对象（例如无捕获的 lambda）。
        template<class Mapper, class ErrorCode, ErrorCode no_error_value>
        inline constexpr bool is_constexpr_error_mapper = requires
        {
            typename std::bool_constant<(std::invoke(Mapper{}, no_error_value), true)>;
        };

        template<class Mapper, class ErrorCode, ErrorCode no_error_value>
        struct error_mapping
        {
            static_assert(std::is_invocable_v<Mapper&, ErrorCode>,
                "error code mapper must be invocable with the source ErrorCode");
            using error_code_type = std::remove_cvref_t<std::invoke_result_t<Mapper&, ErrorCode>>;
            static_assert(std::is_integral_v<error_code_type> || std::is_enum_v<error_code_type>,
                "error code mapper must return an integral or enumeration type");
            static_assert(std::is_empty_v<Mapper> && std::is_default_constructible_v<Mapper>,
                "error code mapper must be a stateless constexpr function object: "
                "the new no_error is computed as mapper(no_error) at compile time");
            static_assert(is_constexpr_error_mapper<Mapper, ErrorCode, no_error_value>,
                "error code mapper must be constexpr-evaluable at no_error: "
                "the new no_error is computed as mapper(no_error) at compile time");
            static constexpr error_code_type new_no_error = std::invoke(Mapper{}, no_error_value);
        };
    }

    class bad_ec_opt_access : public std::exception
    {
        unsigned char buf[sizeof(uintmax_t)]{};
    public:
        template<class Enum> 
        bad_ec_opt_access(Enum e)noexcept
        {
            static_assert(std::is_enum_v<Enum> || std::is_integral_v<Enum>);
            static_assert(sizeof(Enum) <= sizeof(uintmax_t));
            std::array<unsigned char, sizeof(Enum)> arr = std::bit_cast<std::array<unsigned char, sizeof(Enum)>>(e);
            std::copy(arr.begin(), arr.end(), buf);
        }

        const char* what()const noexcept override
        {
            return "access ec_optional with error code";
        }

        bad_ec_opt_access& operator=(const bad_ec_opt_access& other)noexcept
        {
            std::copy(other.buf, other.buf + sizeof(uintmax_t), buf);
            return *this;
        }

        template<class ErrorCode>
        ErrorCode error_code()const noexcept
        {
            static_assert(std::is_enum_v<ErrorCode> || std::is_integral_v<ErrorCode>);
            std::array<unsigned char, sizeof(ErrorCode)> arr{};
            std::copy(buf, buf + sizeof(ErrorCode), arr.begin());
            return std::bit_cast<ErrorCode>(arr);
        }
    };

    struct legacy_function_tag_t
    { };
    inline constexpr legacy_function_tag_t legacy_function_tag{};
    template<class T, class ErrorCode, ErrorCode no_error_value = ErrorCode{0} >
    class ec_optional
    {
        static_assert(!std::is_same_v<std::remove_cv_t<T>, std::nullopt_t>, "T shouldn't be same as std::nullopt_t");
        static_assert(!std::is_same_v<std::remove_cv_t<T>, std::in_place_t>, "T shouldn't be same as std::in_place_t");
        static_assert(std::is_destructible_v<T> && (!std::is_array_v<T>) && (!std::is_reference_v<T>));
        static_assert(std::is_integral_v<ErrorCode> || std::is_enum_v<ErrorCode>);
        // 值和错误码共享同一块存储：含值时 value 生存，出错时 value 不生存，错误码始终生存于 ec_ 。
        // nothing 在出错时作为联合体的活动成员，使对象保持完全初始化（constexpr 与平凡复制都需要）。
        // 联合体的析构函数也按 T 的平凡性条件化，这样含值/出错的切换既不需要额外的标签类型，
        // 也不会把 ec_optional 无条件变成非平凡析构。
        union storage_t
        {
            T value;
            unsigned char nothing;
            constexpr storage_t() noexcept : nothing{} {}
            constexpr ~storage_t() requires (std::is_trivially_destructible_v<T>) = default;
            constexpr ~storage_t() noexcept requires (!std::is_trivially_destructible_v<T>) {}
        };
        ErrorCode ec_;
        storage_t storage_;
    public:
        using value_type = T;
        using error_code_type = ErrorCode;
        static inline constexpr error_code_type no_error = no_error_value;
        template<class Func>
        constexpr ec_optional(legacy_function_tag_t, Func f)noexcept : ec_{no_error}
        {
            ec_ = f(std::addressof(storage_.value));
        }
        constexpr ec_optional(ErrorCode ec)noexcept : ec_{ec}
        {
            if (ec == no_error)
            {
                std::unreachable();
            }
        }
        constexpr ec_optional(std::nullopt_t, ErrorCode ec)noexcept : ec_optional(ec)
        { }
        // 复制/移动构造函数按 T 的平凡性分派为两个前瞻（prospective）重载：
        // 可平凡复制的 T 走默认化的平凡实现，其余情况走用户提供的实现。
        // 同一「种类」的特殊成员函数中只有约束满足且最受约束的那个是 eligible 的（C++20 [class.prop]），
        // 因此这里不需要再按 T 选择不同的载荷辅助类型。
        constexpr ec_optional(const ec_optional&)requires (std::is_trivially_copyable_v<T>) = default;
        constexpr ec_optional(ec_optional&&)requires (std::is_trivially_copyable_v<T>) = default;
        constexpr ec_optional(const ec_optional& other)
            noexcept(std::is_nothrow_copy_constructible_v<T>)
            requires (!std::is_trivially_copyable_v<T> && std::is_copy_constructible_v<T>)
            : ec_{ other.ec_ }
        {
            if (other.ec_ == no_error)
            {
                std::construct_at(std::addressof(storage_.value), other.storage_.value);
            }
        }
        constexpr ec_optional(ec_optional&& other)
            noexcept(std::is_nothrow_move_constructible_v<T>)
            requires (!std::is_trivially_copyable_v<T> && std::is_move_constructible_v<T>)
            : ec_{ other.ec_ }
        {
            if (other.ec_ == no_error)
            {
                std::construct_at(std::addressof(storage_.value), std::move(other.storage_.value));
            }
        }
        // 与复制/移动构造函数同理：可平凡复制时默认化以保持平凡，否则用户提供。
        constexpr ec_optional& operator=(const ec_optional&)requires (std::is_trivially_copyable_v<T>) = default;
        constexpr ec_optional& operator=(ec_optional&&)requires (std::is_trivially_copyable_v<T>) = default;
        constexpr ec_optional& operator=(const ec_optional& other)
            noexcept(std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_copy_assignable_v<T>)
            requires (!std::is_trivially_copyable_v<T> &&
                std::is_copy_constructible_v<T> && std::is_copy_assignable_v<T>)
        {
            if (this == std::addressof(other))
            {
                return *this;
            }
            if (ec_ == other.ec_)
            {
                if (ec_ == no_error)
                {
                    storage_.value = other.storage_.value;
                }
            }
            else if (ec_ == no_error)
            {
                std::destroy_at(std::addressof(storage_.value));
            }
            else if (other.ec_ == no_error)
            {
                std::construct_at(std::addressof(storage_.value), other.storage_.value);
            }
            ec_ = other.ec_;
            return *this;
        }
        constexpr ec_optional& operator=(ec_optional&& other)
            noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>)
            requires (!std::is_trivially_copyable_v<T> &&
                std::is_move_constructible_v<T> && std::is_move_assignable_v<T>)
        {
            if (this == std::addressof(other))
            {
                return *this;
            }
            if (ec_ == other.ec_)
            {
                if (ec_ == no_error)
                {
                    storage_.value = std::move(other.storage_.value);
                }
            }
            else if (ec_ == no_error)
            {
                std::destroy_at(std::addressof(storage_.value));
            }
            else if (other.ec_ == no_error)
            {
                std::construct_at(std::addressof(storage_.value), std::move(other.storage_.value));
            }
            ec_ = other.ec_;
            return *this;
        }
        // 构造过程中不需要把 ec_ 临时置为某个「占位错误码」：
        // 若 T 的构造函数抛出，ec_optional 的析构函数不会运行（对象未构造完成），
        // 而成员 storage_ 的析构函数是空实现，不会去析构尚未构造完成的 value 。
        template<class... Args>
        constexpr ec_optional(std::in_place_t, Args&&... args)
            noexcept(std::is_nothrow_constructible_v<T, Args...>) : ec_{ no_error }
        {
            std::construct_at(std::addressof(storage_.value), std::forward<Args>(args)...);
        }
        constexpr bool has_value()const noexcept
        {
            return ec_ == no_error;
        }
        constexpr bool is_error()const noexcept
        {
            return !has_value();
        }
        constexpr explicit operator bool()const noexcept
        {
            return has_value();
        }
        constexpr void swap(ec_optional& other)noexcept(std::is_nothrow_move_constructible_v<T>&&
            std::is_nothrow_swappable_v<T>)
        {
            if (has_value() != other.has_value())
            {
                if (has_value())
                {
                    ErrorCode ec = other.ec_;
                    other.emplace(other.ec_, std::move(storage_.value));
                    std::destroy_at(std::addressof(storage_.value));
                    this->ec_ = ec;
                }
                else
                {
                    other.swap(*this);
                }
            }
            else
            {
                if (has_value())
                {
                    using std::swap;
                    swap(storage_.value, other.storage_.value);
                }
                std::swap(ec_, other.ec_);
            }
        }
        constexpr void reset(ErrorCode ec)noexcept
        {
            if (ec == no_error)
            {
                std::unreachable();
            }
            if (this->ec_ == no_error)
            {
                std::destroy_at(std::addressof(storage_.value));
            }
            this->ec_ = ec;
        }
        template<class... Args>
        constexpr T& emplace(ErrorCode ec, Args&&... args)
            noexcept(std::is_nothrow_constructible_v<T, Args...>)
        {
            if constexpr (std::is_nothrow_constructible_v<T, Args...>)
            {
                if (has_value())
                {
                    std::destroy_at(std::addressof(storage_.value));
                }
            }
            else
            {
                reset(ec);
            }
            std::construct_at(std::addressof(storage_.value), std::forward<Args>(args)...);
            ec_ = no_error;
            return storage_.value;
        }
        template<class Func>
        constexpr void legacy_function_invoke(Func f)noexcept // 入参不能抛异常
        {
            if (has_value())
            {
                std::destroy_at(std::addressof(storage_.value));
            }
            ec_ = std::move(f)(std::addressof(storage_.value));
        }
        // 析构函数同理：T 可平凡析构时默认化为平凡析构；否则用户提供实现，
        // 含值时销毁 value（storage_t 的析构函数为空，不重复销毁）。
        constexpr ~ec_optional() requires (std::is_trivially_destructible_v<T>) = default;
        constexpr ~ec_optional() requires (!std::is_trivially_destructible_v<T>)
        {
            if (ec_ == no_error)
            {
                std::destroy_at(std::addressof(storage_.value));
            }
        }
        constexpr ErrorCode error_code()const noexcept
        {
            return ec_;
        }
        // 和类型的右投影：返回错误码引用（前置条件：!has_value()）
        constexpr ErrorCode& error() & noexcept
        {
            return ec_;
        }
        constexpr const ErrorCode& error()const & noexcept
        {
            return ec_;
        }
        constexpr ErrorCode&& error() && noexcept
        {
            return std::move(ec_);
        }
        constexpr const ErrorCode&& error()const && noexcept
        {
            return std::move(ec_);
        }
        // ==================== 单子操作 ====================
        template<class F>
        constexpr auto transform(F&& f) &
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>;
            if (has_value())
            {
                return ec_optional<U, ErrorCode, no_error_value>(std::in_place, std::invoke(std::forward<F>(f), value()));
            }
            return ec_optional<U, ErrorCode, no_error_value>(error_code());
        }
        template<class F>
        constexpr auto transform(F&& f) const &
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>;
            if (has_value())
            {
                return ec_optional<U, ErrorCode, no_error_value>(std::in_place, std::invoke(std::forward<F>(f), value()));
            }
            return ec_optional<U, ErrorCode, no_error_value>(error_code());
        }
        template<class F>
        constexpr auto transform(F&& f) &&
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            if (has_value())
            {
                return ec_optional<U, ErrorCode, no_error_value>(std::in_place, std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return ec_optional<U, ErrorCode, no_error_value>(error_code());
        }
        template<class F>
        constexpr auto transform(F&& f) const &&
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            if (has_value())
            {
                return ec_optional<U, ErrorCode, no_error_value>(std::in_place, std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return ec_optional<U, ErrorCode, no_error_value>(error_code());
        }
        // transform_error：映射错误码，并允许同时变换错误码类型。
        // 新错误码类型由 f 的返回类型决定；新哨兵由 f 在编译期作用于 no_error 得到，
        // 即 new_no_error = f(no_error) ，因此 f 必须是无状态、可默认构造的 constexpr 函数对象。
        // 于是错误码映射是带基点类型之间的映射（f 把「无错」映到「无错」）。
        template<class F>
        constexpr auto transform_error(F&& f) &
        {
            using mapping = details::error_mapping<std::remove_cvref_t<F>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, value());
            }
            return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto transform_error(F&& f) const &
        {
            using mapping = details::error_mapping<std::remove_cvref_t<F>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, value());
            }
            return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto transform_error(F&& f) &&
        {
            using mapping = details::error_mapping<std::remove_cvref_t<F>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::move(*this).value());
            }
            return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto transform_error(F&& f) const &&
        {
            using mapping = details::error_mapping<std::remove_cvref_t<F>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::move(*this).value());
            }
            return ec_optional<T, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto and_then(F&& f) &
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(value())>>;
            static_assert(details::is_ec_optional<R>::value, "and_then: F must return an ec_optional");
            static_assert(details::same_error_space<R, ErrorCode, no_error_value>::value,
                "and_then: the returned ec_optional must keep the same ErrorCode and no_error sentinel");
            if (has_value())
            {
                return R(std::invoke(std::forward<F>(f), value()));
            }
            return R(error_code());
        }
        template<class F>
        constexpr auto and_then(F&& f) const &
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(value())>>;
            static_assert(details::is_ec_optional<R>::value, "and_then: F must return an ec_optional");
            static_assert(details::same_error_space<R, ErrorCode, no_error_value>::value,
                "and_then: the returned ec_optional must keep the same ErrorCode and no_error sentinel");
            if (has_value())
            {
                return R(std::invoke(std::forward<F>(f), value()));
            }
            return R(error_code());
        }
        template<class F>
        constexpr auto and_then(F&& f) &&
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            static_assert(details::is_ec_optional<R>::value, "and_then: F must return an ec_optional");
            static_assert(details::same_error_space<R, ErrorCode, no_error_value>::value,
                "and_then: the returned ec_optional must keep the same ErrorCode and no_error sentinel");
            if (has_value())
            {
                return R(std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return R(error_code());
        }
        template<class F>
        constexpr auto and_then(F&& f) const &&
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            static_assert(details::is_ec_optional<R>::value, "and_then: F must return an ec_optional");
            static_assert(details::same_error_space<R, ErrorCode, no_error_value>::value,
                "and_then: the returned ec_optional must keep the same ErrorCode and no_error sentinel");
            if (has_value())
            {
                return R(std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return R(error_code());
        }
        // or_else：旧错误码被 f 消费、不会被搬进结果，因此 R 的错误码类型与 no_error
        // 可以与 *this 不同（含值分支直接用 R(std::in_place, ...) 构造，哨兵来自 R 本身）。
        template<class F>
        constexpr auto or_else(F&& f) &
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(error_code())>>;
            static_assert(details::is_ec_optional<R>::value, "or_else: F must return an ec_optional");
            if (has_value())
            {
                return R(std::in_place, value());
            }
            return R(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto or_else(F&& f) const &
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(error_code())>>;
            static_assert(details::is_ec_optional<R>::value, "or_else: F must return an ec_optional");
            if (has_value())
            {
                return R(std::in_place, value());
            }
            return R(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto or_else(F&& f) &&
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(error_code())>>;
            static_assert(details::is_ec_optional<R>::value, "or_else: F must return an ec_optional");
            if (has_value())
            {
                return R(std::in_place, std::move(*this).value());
            }
            return R(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr auto or_else(F&& f) const &&
        {
            using R = std::remove_cvref_t<std::invoke_result_t<F, decltype(error_code())>>;
            static_assert(details::is_ec_optional<R>::value, "or_else: F must return an ec_optional");
            if (has_value())
            {
                return R(std::in_place, std::move(*this).value());
            }
            return R(std::invoke(std::forward<F>(f), error_code()));
        }
        // ==================== 和类型（bifunctor / 消去） ====================
        // bimap：同时映射值与错误码，错误码类型可以变换。
        // 新错误码类型由 g 的返回类型决定，新哨兵为 g(no_error)（编译期求出），
        // 因此 g 必须是无状态、可默认构造的 constexpr 函数对象；f（值映射）不受此限制。
        template<class F, class G>
        constexpr auto bimap(F&& f, G&& g) &
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>;
            using mapping = details::error_mapping<std::remove_cvref_t<G>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::invoke(std::forward<F>(f), value()));
            }
            return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<G>(g), error_code()));
        }
        template<class F, class G>
        constexpr auto bimap(F&& f, G&& g) const &
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>;
            using mapping = details::error_mapping<std::remove_cvref_t<G>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::invoke(std::forward<F>(f), value()));
            }
            return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<G>(g), error_code()));
        }
        template<class F, class G>
        constexpr auto bimap(F&& f, G&& g) &&
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            using mapping = details::error_mapping<std::remove_cvref_t<G>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<G>(g), error_code()));
        }
        template<class F, class G>
        constexpr auto bimap(F&& f, G&& g) const &&
        {
            using U = std::remove_cv_t<std::invoke_result_t<F, decltype(std::move(*this).value())>>;
            using mapping = details::error_mapping<std::remove_cvref_t<G>, ErrorCode, no_error_value>;
            if (has_value())
            {
                return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::in_place, std::invoke(std::forward<F>(f), std::move(*this).value()));
            }
            return ec_optional<U, typename mapping::error_code_type, mapping::new_no_error>(std::invoke(std::forward<G>(g), error_code()));
        }
        template<class F, class G>
        constexpr auto match(F&& f, G&& g) &
        {
            if (has_value())
            {
                return std::invoke(std::forward<F>(f), value());
            }
            return std::invoke(std::forward<G>(g), error_code());
        }
        template<class F, class G>
        constexpr auto match(F&& f, G&& g) const &
        {
            if (has_value())
            {
                return std::invoke(std::forward<F>(f), value());
            }
            return std::invoke(std::forward<G>(g), error_code());
        }
        template<class F, class G>
        constexpr auto match(F&& f, G&& g) &&
        {
            if (has_value())
            {
                return std::invoke(std::forward<F>(f), std::move(*this).value());
            }
            return std::invoke(std::forward<G>(g), error_code());
        }
        template<class F, class G>
        constexpr auto match(F&& f, G&& g) const &&
        {
            if (has_value())
            {
                return std::invoke(std::forward<F>(f), std::move(*this).value());
            }
            return std::invoke(std::forward<G>(g), error_code());
        }
        // 消去错误码：含值时返回所含值（左值重载复制，右值重载移动），
        // 出错时以错误码调用 f 并把结果转换为 T 。f 的返回值必须能构造 T 。
        template<class F>
        constexpr T value_or_else(F&& f) &
        {
            if (has_value())
            {
                return T(value());
            }
            return T(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr T value_or_else(F&& f) const &
        {
            if (has_value())
            {
                return T(value());
            }
            return T(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr T value_or_else(F&& f) &&
        {
            if (has_value())
            {
                return T(std::move(*this).value());
            }
            return T(std::invoke(std::forward<F>(f), error_code()));
        }
        template<class F>
        constexpr T value_or_else(F&& f) const &&
        {
            if (has_value())
            {
                return T(std::move(*this).value());
            }
            return T(std::invoke(std::forward<F>(f), error_code()));
        }
        constexpr T& value()&
        {
            if (ec_ != no_error)
            {
                throw bad_ec_opt_access{error_code()};
            }
            return storage_.value;
        }
        constexpr T&& value()&&
        {
            if (ec_ != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return std::move(storage_.value);
        }
        constexpr const T& value()const &
        {
            if (ec_ != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return storage_.value;
        }
        constexpr const T&& value()const &&
        {
            if (ec_ != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return std::move(storage_.value);
        }
        constexpr T* operator->()noexcept
        {
            return std::addressof(storage_.value);
        }
        constexpr const T* operator->()const noexcept
        {
            return std::addressof(storage_.value);
        }
        constexpr T& operator*()& noexcept
        {
            return storage_.value;
        }
        constexpr T&& operator*() && noexcept
        {
            return std::move(storage_.value);
        }
        constexpr const T& operator*()const & noexcept
        {
            return storage_.value;
        }
        constexpr const T&& operator*()const && noexcept
        {
            return std::move(storage_.value);
        }
    };

    template<class T, class ErrorCode, ErrorCode no_error_value>
    constexpr void swap(ec_optional<T, ErrorCode, no_error_value>& l, ec_optional<T, ErrorCode, no_error_value>& r)
        noexcept(noexcept(l.swap(r)))
    {
        l.swap(r);
    }
}
