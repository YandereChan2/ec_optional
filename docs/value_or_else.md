# `Yc::ec_optional<T,ErrorCode,no_error_value>::value_or_else`

```C++
template<class F>
constexpr T value_or_else(F&& f) &; //(1)
```

```C++
template<class F>
constexpr T value_or_else(F&& f) const &; //(2)
```

```C++
template<class F>
constexpr T value_or_else(F&& f) &&; //(3)
```

```C++
template<class F>
constexpr T value_or_else(F&& f) const &&; //(4)
```

消去错误码：若 `*this` _含值_ ，返回所含值；若 `*this` _出错_ ，以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对错误码调用 `f` ，并把结果转换为 `T` 返回。

`f` 的返回值必须能构造 `T` 。这是 [`std::expected::value_or`](https://zh.cppreference.com/w/cpp/utility/expected/value_or) 的函数化版本：默认值由错误码计算得到，类似于 Rust 的 [`Result::unwrap_or_else`](https://doc.rust-lang.org/std/result/enum.Result.html#method.unwrap_or_else) 。

返回类型总是 `T` ，因此调用后不再有 _出错_ 状态，错误码被「脱掉」。

## 参数

|||
|-:|-|
|`f`|-|对错误码应用、其结果作为返回值的函数对象。|

## 返回值

若 _含值_ ：`T(value())`；若 _出错_ ：`T(std::invoke(std::forward<F>(f), error_code()))`。

(1)(2) 复制所含值，(3) 移动所含值，(4) 由于 `*this` 为 const 右值引用，所含值无法移动，仍然复制。

## 异常

`T` 的复制/移动构造函数，或 `f` 所抛出的任何异常。

## 注释

 - `value_or_else(f)` 等价于 `match([](const T& v) { return T(v); }, f)`（右值重载对应移动版本），但不必让两个分支返回同一类型：`f` 的结果只需要能构造 `T` 。
 - 与 [`value()`](value.md) 不同，此函数在 _出错_ 时不会抛出 [`bad_ec_opt_access`](bad_ec_opt_access.md) ，而是用 `f` 把错误码「消费」成一个普通值。
 - `ec_optional` 不像 `std::expected` 那样提供 `value_or` ：错误码本身携带信息，默认值通常需要由错误码计算得到，所以提供的是这个接收函数对象的重载。
 - 若要保留和类型而只映射错误码，用 [`transform_error`](transform_error.md) ；若要在 _出错_ 时改走另一条可能仍然 _出错_ 的路径，用 [`or_else`](or_else.md) 。
