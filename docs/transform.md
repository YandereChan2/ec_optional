# `Yc::ec_optional<T,ErrorCode,no_error_value>::transform`

```C++
template<class F>
constexpr auto transform(F&& f) &; //(1)
```

```C++
template<class F>
constexpr auto transform(F&& f) const &; //(2)
```

```C++
template<class F>
constexpr auto transform(F&& f) &&; //(3)
```

```C++
template<class F>
constexpr auto transform(F&& f) const &&; //(4)
```

若 `*this` _含值_ ，以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对所含值调用 `f`，并把结果包进新的 `ec_optional` 返回；若 `*this` _出错_ ，则返回携带相同错误码的 `ec_optional`。

返回类型为 `ec_optional<U, ErrorCode, no_error_value>`，其中 `U` 为 `std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>`。错误码类型与 `no_error` 哨兵保持不变。

## 参数

|||
|-:|-|
|`f`|-|对所含值应用的函数对象|

## 返回值

若 _含值_ ：`ec_optional<U, ErrorCode, no_error_value>(std::in_place, std::invoke(std::forward<F>(f), value()))`；若 _出错_ ：`ec_optional<U, ErrorCode, no_error_value>(error_code())`。

## 异常

`f` 或 `U` 的构造函数所抛出的任何异常。
