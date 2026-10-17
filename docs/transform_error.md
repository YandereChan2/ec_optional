# `Yc::ec_optional<T,ErrorCode,no_error_value>::transform_error`

```C++
template<class F>
constexpr auto transform_error(F&& f) &; //(1)
```

```C++
template<class F>
constexpr auto transform_error(F&& f) const &; //(2)
```

```C++
template<class F>
constexpr auto transform_error(F&& f) &&; //(3)
```

```C++
template<class F>
constexpr auto transform_error(F&& f) const &&; //(4)
```

若 `*this` _出错_ ，以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对错误码调用 `f` ，并把结果作为新的错误码包进 `ec_optional`；若 `*this` _含值_ ，则把所含值移入（或复制进）新的 `ec_optional`。

返回类型为 `ec_optional<T, NewErrorCode, new_no_error>`，其中：

 - `NewErrorCode` 为 `std::remove_cvref_t<std::invoke_result_t<F&, ErrorCode>>` ，即错误码类型**可以改变**；
 - `new_no_error` 为 `f(no_error)` ，即新哨兵由映射在**编译期**作用于原 `no_error` 得到。

因此 `f` 必须是无状态、可默认构造、可在常量表达式中调用的函数对象（例如无捕获的 lambda），并且它必须把原 `no_error` 映射为目标类型的 `no_error` ：

```C++
enum class src { ok = 0, io = 1 };
enum class app { ok = 1, io = 2 };   // 该类型的 OK 值不是 0

auto r = opt.transform_error([](src e) { return e == src::ok ? app::ok : app::io; });
// decltype(r) 为 ec_optional<T, app, app::ok>，哨兵是 app::ok(1)，而不是 0
```

## 参数

|||
|-:|-|
|`f`|-|对错误码应用的函数对象；必须是无状态、可默认构造、可在常量表达式中调用的对象|

## 返回值

若 _含值_ ：`ec_optional<T, NewErrorCode, new_no_error>(std::in_place, value())`；若 _出错_ ：`ec_optional<T, NewErrorCode, new_no_error>(std::invoke(std::forward<F>(f), error_code()))`。

(1)(2) 复制所含值，(3) 移动所含值，(4) 由于 `*this` 为 const 右值引用，所含值无法移动，仍然复制。

## 异常

`f` 、`T` 的复制/移动构造函数、以及构造 `NewErrorCode` 时所抛出的任何异常。

## 注释

 - **前置条件**：对任何可达的错误码 `e != no_error` ，都必须有 `f(e) != new_no_error` ，否则会命中错误码构造函数中 `ec == no_error` 的未定义情形。当 `f` 把原 `no_error` 映成新类型真正的「无错」值时，此条件自然成立。
 - **为什么 `f` 必须是 constexpr**：新哨兵是结果类型的模板实参，必须是编译期常量，而它由 `f(no_error)` 求得。这同时表达了类型论上的要求：错误码映射必须是**带基点类型之间的映射**（把「无错」映到「无错」），否则结果类型就没有确定的哨兵可用。
 - 同类型映射（`ErrorCode` 不变）是此接口的特例：直接写 `[](E e) { return ...; }` ，返回类型与本对象相同。
 - 若映射无法在常量表达式中求值（例如需要捕获运行时状态），不能使用此接口；可改用 [`match`](match.md) 显式构造目标 `ec_optional` ，或先用 [`or_else`](or_else.md) 消费错误码。
 - 若要把错误码直接「消费」成普通值，用 [`value_or_else`](value_or_else.md) 。
