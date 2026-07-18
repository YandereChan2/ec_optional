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
namespace Yc
{
    namespace details
    {
        template<class T, class ErrorCode, ErrorCode no_err = ErrorCode{ 0 } >
        struct ec_optional_trivially_copyable
        {
            ErrorCode ec;
            union U
            {
                T t;
                constexpr U() noexcept {}
                ~U() = default;
            }u;
            constexpr ec_optional_trivially_copyable(ErrorCode ec)noexcept : ec{ec}
            { }
            constexpr ec_optional_trivially_copyable(const ec_optional_trivially_copyable&) = default;
            constexpr ec_optional_trivially_copyable& operator=(const ec_optional_trivially_copyable&) = default;
            ~ec_optional_trivially_copyable() = default;
        };
        template<class T, class ErrorCode, ErrorCode no_err = ErrorCode{ 0 } >
        struct ec_optional_trivially_destructable
        {
            ErrorCode ec;
            union U
            {
                T t;
                constexpr U() noexcept {}
                ~U() = default;
            }u;
            constexpr ec_optional_trivially_destructable(ErrorCode ec)noexcept : ec{ec}
            { }
            constexpr ec_optional_trivially_destructable(const ec_optional_trivially_destructable& other)
                noexcept(std::is_nothrow_copy_constructible_v<T>): ec{other.ec }
            {
                static_assert(std::is_copy_constructible_v<T>);
                if (other.ec == no_err)
                {
                    std::construct_at(std::addressof(u.t), other.u.t);
                }
            }
            constexpr ec_optional_trivially_destructable(ec_optional_trivially_destructable&& other)
                noexcept(std::is_nothrow_move_constructible_v<T>) : ec{ other.ec }
            {
                static_assert(std::is_move_constructible_v<T>);
                if (other.ec == no_err)
                {
                    std::construct_at(std::addressof(u.t), std::move(other.u.t));
                }
            }
            constexpr ec_optional_trivially_destructable& operator=(const ec_optional_trivially_destructable& other)
                noexcept(std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_copy_assignable_v<T>)
            {
                static_assert(std::is_copy_constructible_v<T> && std::is_copy_assignable_v<T>);
                if (this == std::addressof(other))
                {
                    return *this;
                }
                if (ec == other.ec)
                {
                    if (ec == no_err)
                    {
                        u.t = other.u.t;
                    }
                }
                else
                {
                    if (ec == no_err)
                    {
                        std::destroy_at(std::addressof(u.t));
                    }
                    else
                    {
                        if (other.ec == no_err)
                        {
                            std::construct_at(std::addressof(u.t), other.u.t);
                        }
                    }
                }
                ec = other.ec;
                return *this;
            }
            constexpr ec_optional_trivially_destructable& operator=(ec_optional_trivially_destructable&& other)
                noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>)
            {
                static_assert(std::is_move_constructible_v<T> && std::is_move_assignable_v<T>);
                if (this == std::addressof(other))
                {
                    return *this;
                }
                if (ec == other.ec)
                {
                    if (ec == no_err)
                    {
                        u.t = std::move(other.u.t);
                    }
                }
                else
                {
                    if (ec == no_err)
                    {
                        std::destroy_at(std::addressof(u.t));
                    }
                    else
                    {
                        if (other.ec == no_err)
                        {
                            std::construct_at(std::addressof(u.t), std::move(other.u.t));
                        }
                    }
                }
                ec = other.ec;
                return *this;
            }
            ~ec_optional_trivially_destructable() = default;
        };
        template<class T, class ErrorCode, ErrorCode no_err = ErrorCode{ 0 } >
        struct ec_optional_normal
        {
            ErrorCode ec;
            union U
            {
                T t;
                constexpr U() noexcept {}
                ~U()
                { }
            }u;
            constexpr ec_optional_normal(ErrorCode ec)noexcept : ec{ec}
            { }
            constexpr ec_optional_normal(const ec_optional_normal& other)
                noexcept(std::is_nothrow_copy_constructible_v<T>) : ec{ other.ec }
            {
                static_assert(std::is_copy_constructible_v<T>);
                if (other.ec == no_err)
                {
                    std::construct_at(std::addressof(u.t), other.u.t);
                }
            }
            constexpr ec_optional_normal(ec_optional_normal&& other)
                noexcept(std::is_nothrow_move_constructible_v<T>) : ec{ other.ec }
            {
                static_assert(std::is_move_constructible_v<T>);
                if (other.ec == no_err)
                {
                    std::construct_at(std::addressof(u.t), std::move(other.u.t));
                }
            }
            constexpr ec_optional_normal& operator=(const ec_optional_normal& other)
                noexcept(std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_copy_assignable_v<T>)
            {
                static_assert(std::is_copy_constructible_v<T> && std::is_copy_assignable_v<T>);
                if (this == std::addressof(other))
                {
                    return *this;
                }
                if (ec == other.ec)
                {
                    if (ec == no_err)
                    {
                        u.t = other.u.t;
                    }
                }
                else
                {
                    if (ec == no_err)
                    {
                        std::destroy_at(std::addressof(u.t));
                    }
                    else
                    {
                        if (other.ec == no_err)
                        {
                            std::construct_at(std::addressof(u.t), other.u.t);
                        }
                    }
                }
                ec = other.ec;
                return *this;
            }
            constexpr ec_optional_normal& operator=(ec_optional_normal&& other)
                noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>)
            {
                static_assert(std::is_move_constructible_v<T> && std::is_move_assignable_v<T>);
                if (this == std::addressof(other))
                {
                    return *this;
                }
                if (ec == other.ec)
                {
                    if (ec == no_err)
                    {
                        u.t = std::move(other.u.t);
                    }
                }
                else
                {
                    if (ec == no_err)
                    {
                        std::destroy_at(std::addressof(u.t));
                    }
                    else
                    {
                        if (other.ec == no_err)
                        {
                            std::construct_at(std::addressof(u.t), std::move(other.u.t));
                        }
                    }
                }
                ec = other.ec;
                return *this;
            }
            constexpr ~ec_optional_normal()
            {
                if (ec == no_err)
                {
                    std::destroy_at(std::addressof(u.t));
                }
            }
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

        bad_ec_opt_access(const bad_ec_opt_access&) = default;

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
    { explicit legacy_function_tag_t() = default; };
    inline constexpr legacy_function_tag_t legacy_function_tag{};
    template<class T, class ErrorCode, ErrorCode no_err = ErrorCode{0} >
    class ec_optional
    {
        static_assert(!std::is_same_v<std::remove_cv_t<T>, std::nullopt_t>, "T shouldn't be same as std::nullopt_t");
        static_assert(!std::is_same_v<std::remove_cv_t<T>, std::in_place_t>, "T shouldn't be same as std::in_place_t");
        static_assert(std::is_destructible_v<T> && (!std::is_array_v<T>) && (!std::is_reference_v<T>));
        static_assert(std::is_integral_v<ErrorCode> || std::is_enum_v<ErrorCode>);
        std::conditional_t<std::is_trivially_copyable_v<T>,
            details::ec_optional_trivially_copyable<T, ErrorCode, no_err>,
            std::conditional_t<std::is_trivially_destructible_v<T>,
            details::ec_optional_trivially_destructable<T, ErrorCode, no_err>,
            details::ec_optional_normal<T, ErrorCode, no_err>>> opt;
        static constexpr ErrorCode default_error()noexcept
        {
            if constexpr (std::is_integral_v<ErrorCode>)
            {
                return no_err ^ ((ErrorCode)1);
            }
            else
            {
                return ErrorCode((std::underlying_type_t<ErrorCode>)(no_err) ^ 1);
            }
        }
        static inline constexpr ErrorCode default_err = default_error();
        static_assert(no_err != default_err);
    public:
        using value_type = T;
        using error_code_type = ErrorCode;
        static inline constexpr error_code_type no_error = no_err;
        template<class Func>
        constexpr ec_optional(legacy_function_tag_t, Func f)noexcept : opt{no_error}
        {
            opt.ec = f(std::addressof(opt.u.t));
        }
        constexpr ec_optional(ErrorCode ec)noexcept : opt{ec}
        {
            if (ec == no_error)
            {
                *(int*)nullptr;
            }
        }
        constexpr ec_optional(std::nullopt_t, ErrorCode ec)noexcept : ec_optional(ec)
        { }
        ec_optional(const ec_optional&) = default;
        ec_optional(ec_optional&&) = default;
        template<class... Args>
        constexpr ec_optional(std::in_place_t, Args&&... args)
            noexcept(std::is_nothrow_constructible_v<T, Args...>) : opt{no_error}
        {
            opt.ec = default_err;
            std::construct_at(std::addressof(opt.u.t), std::forward<Args>(args)...);
            opt.ec = no_error;
        }
        constexpr bool has_value()const noexcept
        {
            return opt.ec == no_error;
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
                    ErrorCode ec = other.opt.ec;
                    other.emplace(other.opt.ec, std::move(opt.u.t));
                    std::destroy_at(std::addressof(opt.u.t));
                    opt.ec = ec;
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
                    swap(opt.u.t, other.opt.u.t);
                }
                std::swap(opt.ec, other.opt.ec);
            }
        }
        constexpr void reset(ErrorCode ec)noexcept
        {
            if (ec == no_error)
            {
                *(int*)nullptr;
            }
            if (this->opt.ec == no_error)
            {
                std::destroy_at(std::addressof(opt.u.t));
            }
            this->opt.ec = ec;
        }
        template<class... Args>
        constexpr T& emplace(ErrorCode ec, Args&&... args)
            noexcept(std::is_nothrow_constructible_v<T, Args...>)
        {
            if constexpr (!std::is_nothrow_constructible_v<T, Args...>)
            {
                if (ec == no_error)
                {
                    *(int*)nullptr;
                }
            }
            struct _guard
            {
                ErrorCode* tmp{};
                ErrorCode ec;
                ~_guard()
                {
                    if (tmp)
                    {
                        *tmp = ec;
                    }
                }
            }guard{std::addressof(opt.ec), ec};
            std::construct_at(std::addressof(opt.u.t), std::forward<Args>(args)...);
            opt.ec = no_error;
            guard.tmp = nullptr;
            return opt.u.t;
        }
        template<class Func>
        constexpr void legacy_function_invoke(Func f)noexcept // 入参不能抛异常
        {
            if (has_value())
            {
                std::destroy_at(std::addressof(opt.u.t));
            }
            opt.ec = std::move(f)(std::addressof(opt.u.t));
        }
        ~ec_optional() = default;
        constexpr ErrorCode error_code()const noexcept
        {
            return opt.ec;
        }
        constexpr T& value()&
        {
            if (opt.ec != no_error)
            {
                throw bad_ec_opt_access{error_code()};
            }
            return opt.u.t;
        }
        constexpr T&& value()&&
        {
            if (opt.ec != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return std::move(opt.u.t);
        }
        constexpr const T& value()const &
        {
            if (opt.ec != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return opt.u.t;
        }
        constexpr const T&& value()const &&
        {
            if (opt.ec != no_error)
            {
                throw bad_ec_opt_access{ error_code() };
            }
            return std::move(opt.u.t);
        }
        constexpr T* operator->()noexcept
        {
            return std::addressof(opt.u.t);
        }
        constexpr const T* operator->()const noexcept
        {
            return std::addressof(opt.u.t);
        }
        constexpr T& operator*()& noexcept
        {
            return opt.u.t;
        }
        constexpr T&& operator*() && noexcept
        {
            return std::move(opt.u.t);
        }
        constexpr const T& operator*()const & noexcept
        {
            return opt.u.t;
        }
        constexpr const T&& operator*()const && noexcept
        {
            return std::move(opt.u.t);
        }
    };

    template<class T, class ErrorCode, ErrorCode no_err>
    constexpr void swap(ec_optional<T, ErrorCode, no_err>& l, ec_optional<T, ErrorCode, no_err>&r)
        noexcept(std::is_nothrow_move_constructible_v<T>&&std::is_nothrow_swappable_v<T>)
    {
        l.swap(r);
    }
}