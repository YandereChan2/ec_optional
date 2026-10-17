# `Yc::ec_optional<T,ErrorCode,no_error_value>::or_else`

```C++
template<class F>
constexpr auto or_else(F&& f) &; //(1)
```

```C++
template<class F>
constexpr auto or_else(F&& f) const &; //(2)
```

```C++
template<class F>
constexpr auto or_else(F&& f) &&; //(3)
```

```C++
template<class F>
constexpr auto or_else(F&& f) const &&; //(4)
```

若 `*this` _出错_ ，返回以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对错误码调用 `f` 的结果；若 `*this` _含值_ ，则返回携带相同值的 `ec_optional`。

`f` 必须返回某个 `ec_optional` 特化。返回类型即 `f` 的返回类型（去除引用与 cv 限定），其**错误码类型与 `no_error` 哨兵可以与本对象不同**：_出错_ 分支中旧错误码被 `f` 消费、`R` 由 `f` 直接构造；_含值_ 分支用 `R(std::in_place, value())` 构造，哨兵来自 `R` 自身。由于没有旧错误码被搬进新错误码空间，这里不需要 `transform_error` 那样的编译期哨兵推导。

> 注意：_含值_ 分支要求该返回类型的值类型可由 `T` 构造。

## 参数

|||
|-:|-|
|`f`|-|对错误码应用、并返回 `ec_optional` 的函数对象|

## 返回值

若 _含值_ ：`R(std::in_place, value())`；若 _出错_ ：`std::invoke(std::forward<F>(f), error_code())`，其中 `R` 为 `f` 的返回类型（去除引用与 cv 限定）。

(1)(2) 把所含值以 `T&`/`const T&` 复制进 `R` ，(3) 以 `T&&` 移入，(4) 以 `const T&&` 传入（仍为复制）。

## 异常

`f` 或 `R` 的构造函数所抛出的任何异常。

## 注释

 - 与 [`and_then`](and_then.md) 的不对称：`and_then` 要把旧错误码搬进结果，因此要求错误码空间一致；`or_else` 消费旧错误码，因此可以换错误码类型（`std::expected::or_else` 也是这样）。
 - 若要在 _出错_ 时把错误码**变换**成另一种错误码类型的值（而不是换成另一条 `ec_optional` 路径），用 [`transform_error`](transform_error.md) 。
