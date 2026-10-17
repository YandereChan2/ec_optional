# `Yc::ec_optional<T,ErrorCode,no_error_value>::match`

```C++
template<class F, class G>
constexpr auto match(F&& f, G&& g) &; //(1)
```

```C++
template<class F, class G>
constexpr auto match(F&& f, G&& g) const &; //(2)
```

```C++
template<class F, class G>
constexpr auto match(F&& f, G&& g) &&; //(3)
```

```C++
template<class F, class G>
constexpr auto match(F&& f, G&& g) const &&; //(4)
```

和类型的消去子（eliminator，亦称 `either` / `visit` / `fold`）。若 `*this` _含值_ ，以 [`std::invoke`](https://zh.cppreference.com/w/cpp/utility/functional/invoke) 对所含值调用 `f`；若 _出错_ ，对错误码调用 `g`。

`f` 与 `g` 的返回类型必须相同。

## 参数

|||
|-:|-|
|`f`|-|_含值_ 时对所含值应用的函数对象|
|`g`|-|_出错_ 时对错误码应用的函数对象|

## 返回值

若 _含值_ ：`std::invoke(std::forward<F>(f), value())`；若 _出错_ ：`std::invoke(std::forward<G>(g), error_code())`。

## 异常

`f` 或 `g` 所抛出的任何异常。
