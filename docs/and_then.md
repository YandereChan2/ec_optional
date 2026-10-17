# `Yc::ec_optional<T,ErrorCode,no_error_value>::and_then`

```C++
template<class F>
constexpr auto and_then(F&& f) &; //(1)
```

```C++
template<class F>
constexpr auto and_then(F&& f) const &; //(2)
```

```C++
template<class F>
constexpr auto and_then(F&& f) &&; //(3)
```

```C++
template<class F>
constexpr auto and_then(F&& f) const &&; //(4)
```

若 `*this` _含值_ ，返回以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对所含值调用 `f` 的结果；若 `*this` _出错_ ，则返回携带相同错误码的 `ec_optional`。

`f` 必须返回某个 `ec_optional` 特化，且该特化必须与本对象具有**相同的 `ErrorCode` 与 `no_error` 哨兵**（由 `details::same_error_space` 在编译期检查，不满足时 `static_assert` 报错）。返回类型即 `f` 的返回类型（去除引用与 cv 限定）。

> 注释：错误码类型与哨兵不变这一保证，使 _出错_ 分支的 `R(error_code())` 总是良构的（错误码保证不等于 `no_error`）。若需要更换错误码类型，用 [`transform_error`](transform_error.md) 显式映射（它会推导新哨兵），或用 [`or_else`](or_else.md) 消费旧错误码。

## 参数

|||
|-:|-|
|`f`|-|对所含值应用、并返回 `ec_optional` 的函数对象|

## 返回值

若 _含值_ ：`std::invoke(std::forward<F>(f), value())`；若 _出错_ ：`R(error_code())`，其中 `R` 为 `f` 的返回类型（去除引用与 cv 限定）。

(1)(2) 把所含值以 `T&`/`const T&` 传给 `f` ，(3) 以 `T&&` 传入并移出所含值，(4) 以 `const T&&` 传入（仍为复制）。

## 异常

`f` 或 `R` 的构造函数所抛出的任何异常。
