# `Yc::ec_optional<T,ErrorCode,no_error_value>::bimap`

```C++
template<class F, class G>
constexpr auto bimap(F&& f, G&& g) &; //(1)
```

```C++
template<class F, class G>
constexpr auto bimap(F&& f, G&& g) const &; //(2)
```

```C++
template<class F, class G>
constexpr auto bimap(F&& f, G&& g) &&; //(3)
```

```C++
template<class F, class G>
constexpr auto bimap(F&& f, G&& g) const &&; //(4)
```

双函子（bifunctor）映射：同时对值的分量与错误码的分量应用函数。若 `*this` _含值_ ，返回以 `f(value())` 构造值的新 `ec_optional` ；若 _出错_ ，返回以 `g(error_code())` 作为错误码的新 `ec_optional` 。

返回类型为 `ec_optional<U, NewErrorCode, new_no_error>`，其中：

 - `U` 为 `std::remove_cv_t<std::invoke_result_t<F, decltype(value())>>` ；
 - `NewErrorCode` 为 `std::remove_cvref_t<std::invoke_result_t<G&, ErrorCode>>` ；
 - `new_no_error` 为 `g(no_error)` ，在编译期求出。

即错误码类型**可以改变**，规则与 [`transform_error`](transform_error.md) 完全相同：`g` 必须是无状态、可默认构造、可在常量表达式中调用的函数对象，并把原 `no_error` 映成目标类型的 `no_error` 。值映射 `f` 没有这些限制（它只在运行时被调用）。

## 参数

|||
|-:|-|
|`f`|-|对所含值应用的函数对象|
|`g`|-|对错误码应用的函数对象；必须是无状态、可默认构造、可在常量表达式中调用的对象|

## 返回值

若 _含值_ ：`ec_optional<U, NewErrorCode, new_no_error>(std::in_place, std::invoke(std::forward<F>(f), value()))`；若 _出错_ ：`ec_optional<U, NewErrorCode, new_no_error>(std::invoke(std::forward<G>(g), error_code()))`。

(1)(2) 复制所含值，(3) 移动所含值，(4) 由于 `*this` 为 const 右值引用，所含值无法移动，仍然复制。

## 异常

`f` 、`g` 、`U` 与 `NewErrorCode` 的构造函数所抛出的任何异常。

## 注释

 - 等价于 [`transform`](transform.md) 与 [`transform_error`](transform_error.md) 的融合：`bimap(f, g)` 的结果（类型与值）与 `transform(f).transform_error(g)` 相同，但少一次值或错误码的搬运。
 - 前置条件同 `transform_error` ：对任何可达的错误码 `e != no_error` ，`g(e) != new_no_error` 。
 - 若 `g` 无法在常量表达式中求值，请改用 [`match`](match.md) 显式构造结果。
