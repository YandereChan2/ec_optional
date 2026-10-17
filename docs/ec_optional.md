# `Yc::ec_optional`

在文件 `"ec_optional.h"` 定义

```C++
template<
    class T,
    class ErrorCode,
    ErrorCode no_error_value = ErrorCode{0}
>class ec_optional;
```

`ec_optional` 是对出参-错误码风格结果的轻量化封装。`ec_optional` 的任何实例在同一个时间点要么 _含值_ ，要么 _出错_ 。如果对象 _出错_ 那么它保有一个确定的错误码，不能是 `no_error` 。如果对象 _含值_ 那么获取其错误码会得到 `no_error` 。

如果一个 `ec_optional` 含值，那么保证该值[内嵌](https://zh.cppreference.com/w/cpp/language/objects#Address)于 `ec_optional` 对象。因此，`ec_optional` 对象模拟的是对象而非指针，尽管定义了 [`operator*`](operator_star.md) 和 [`operator->`](operator_star.md) 运算符。

当一个 `ec_optional<T, ErrorCode, no_error_value>` 类型的对象被[按语境转换到 `bool`](https://zh.cppreference.com/w/cpp/language/implicit_cast#Contextual_conversions) 时，对象 _含值_ 的情况下转换返回 `true`， _出错_ 的情况下返回 `false`。

`ec_optional` 对象在以 [`std::in_place_t`](https://zh.cppreference.com/w/cpp/utility/in_place) 原位构造，或复制/移动自另一 _含值_ 的 `ec_optional` 时 _含值_ ；在被以错误码或 [`std::nullopt_t`](https://zh.cppreference.com/w/cpp/utility/optional/nullopt_t) 类型的值初始化，或复制/移动自 _出错_ 的 `ec_optional` 对象，或调用了成员函数 [`reset()`](reset.md) 时会 _出错_ 。

`ec_optional` 的值不能是数组，引用或者（可有 cv 限定的） `void` ：如果以这些类型实例化 `ec_optional`，那么程序非良构。另外，如果以（可有 cv 限定的）标签类型 [`std::nullopt_t`](https://zh.cppreference.com/w/cpp/utility/optional/nullopt_t) 或 [`std::in_place_t`](https://zh.cppreference.com/w/cpp/utility/in_place) 实例化 `ec_optional` ，那么程序非良构。

## 模板参数

| | |
|-:|:-|
|`T`|要为之管理值的类型。该类型必须满足 [_可析构 (Destructible)_](https://zh.cppreference.com/w/cpp/named_req/Destructible) 的要求。（特别是不允许数组和引用类型）|
|`ErrorCode`|错误码的类型，必须是整数类型或者枚举类型。|
|`no_error_value`|表示对象 _含值_ 的特殊错误码值，默认为使用字面量 `0` 初始化的值，以匹配C语言错误处理的实践。|

## 成员类型

|成员类型|定义|
|-:|:-|
|`value_type`|`T`|
|`error_code_type`|`ErrorCode`|

## 成员常量

| | |
|-:|:-|
|`no_error`|对象 _含值_ 时使用的错误码，其值等于模板实参 `no_error_value` 。|

## 数据成员

| | |
|-:|:-|
|_`ec_`_|表示对象是否 _含值_ ，以及 _出错_ 时存储错误码于此。（仅用于阐释的成员对象）|
|_`storage_`_|含值时存储所含值于此。（仅用于阐释的成员对象）|

## 成员函数

| | |
|:-|:-|
|[（构造函数）](constructor.md)|构造 `ec_optional` <br>（公开成员函数）|
|[（析构函数）](destructor.md)|析构 `ec_optional` <br>（公开成员函数）|
|[`operator=`](operator_assignment.md)|对内容赋值<br>(公开成员函数)|

### 观察器

| | |
|:-|:-|
|[`operator->`<br>`operator*`](operator_star.md)|访问所含值<br>（公开成员函数）|
|[`operator bool`<br>`has_value`<br>`is_error`](has_value.md)|检查对象是否 _含值_ / _出错_ <br>（公开成员函数）|
|[`value`](value.md)|返回所含值<br>（公开成员函数）|
|[`error`](error.md)|返回错误码引用<br>（公开成员函数）|
|[`error_code`](error_code.md)|返回错误码（按值）<br>（公开成员函数）|

### 修改器

| | |
|:-|:-|
|[`swap`](swap.md)|交换内容<br>（公开成员函数）|
|[`reset`](reset.md)|销毁所含值，并设置对象为 _出错_ ，并配置错误码<br>（公开成员函数）|
|[`emplace`](emplace.md)|原位构造一个值，如果构造抛出异常那么设置它 _出错_ 并配置错误码，<br>（公开成员函数）|
|[`legacy_function_invoke`](legacy_function_invoke.md)|使用C风格初始化其为 _含值_ 或 _出错_<br>（公开成员函数）|

### 单子操作

| | |
|:-|:-|
|[`transform`](transform.md)|对所含值应用函数并返回新的 `ec_optional`（错误码不变）<br>（公开成员函数）|
|[`transform_error`](transform_error.md)|对错误码应用函数并返回新的 `ec_optional`（可变换错误码类型）<br>（公开成员函数）|
|[`and_then`](and_then.md)|对所含值应用返回 `ec_optional` 的函数（错误码类型不变）<br>（公开成员函数）|
|[`or_else`](or_else.md)|对错误码应用返回 `ec_optional` 的函数（可变换错误码类型）<br>（公开成员函数）|
|[`bimap`](bimap.md)|同时对值与错误码应用函数并返回新的 `ec_optional`（可变换错误码类型）<br>（公开成员函数）|
|[`match`](match.md)|和类型的消去：按状态选择函数应用<br>（公开成员函数）|
|[`value_or_else`](value_or_else.md)|消去错误码：含值时返回值，否则返回错误码经函数对象转换的结果<br>（公开成员函数）|

## 非成员函数

| | |
|:-|:-|
|[`swap`](adl_swap.md)|交换内容<br>（函数模板）|

## 辅助类

| | |
|:-|:-|
|[`legacy_function_tag_t`](legacy_function_tag.md)|指示 `ec_optional` 构造函数使用C风格方式初始化<br>（类）|
|[`bad_ec_opt_access`](bad_ec_opt_access.md)|调用 [`value`](value.md) 访问 _出错_ 的 `ec_optional` 时抛出的异常<br>（类）|

## 辅助对象

| | |
|:-|:-|
|[`legacy_function_tag`](legacy_function_tag.md)|[`legacy_function_tag_t`](legacy_function_tag.md) 类型的对象<br>（常量）|

## 注释

`ec_optional` 的特殊成员函数是 _条件性平凡_ 的：

 - 如果 `T` 满足[_可平凡复制 (TriviallyCopyable)_](https://zh.cppreference.com/w/cpp/named_req/TriviallyCopyable)，那么 `ec_optional` 可平凡复制：其复制/移动构造函数与复制/移动赋值运算符都平凡。
 - 如果 [`std::is_trivially_destructible_v<T>`](https://zh.cppreference.com/w/cpp/types/is_destructible) 为 `true` ，那么 `ec_optional` 可平凡析构。

实现上，这些条件性平凡的特殊成员函数由带 `requires` 约束的（前瞻）重载直接表达：可平凡的情形显式默认化，其余情形由用户提供，两者中只有约束被满足的那个是 _eligible_ 的特殊成员函数（[P0848R3](https://wg21.link/p0848r3)）。因此不需要再按 `T` 的平凡性选择不同的载荷辅助类型。

此外，复制/移动构造函数与复制/移动赋值运算符只有在 `T` 具有相应的操作时才参与重载决议：例如 `T` 不可复制构造时，`ec_optional<T, ...>` 也不可复制构造，而不是在实例化时报错。参见[构造函数](constructor.md)与 [`operator=`](operator_assignment.md) 。

## 错误码类型

各函数式接口对错误码类型的态度并不相同：

| 接口 | 错误码类型 |
|:-|:-|
| [`transform`](transform.md) | 不变 |
| [`transform_error`](transform_error.md) | **可以变换**：新类型由 `f` 的返回类型决定；新哨兵由 `f(no_error)` 在编译期求出，因此 `f` 必须是无状态、可默认构造的 constexpr 函数对象 |
| [`bimap`](bimap.md) | **可以变换**，规则同 `transform_error`（作用在错误码映射 `g` 上）；值映射 `f` 无此限制 |
| [`and_then`](and_then.md) | 必须与本对象相同（`ErrorCode` 与 `no_error` 都相同），因为 _出错_ 分支要把旧错误码搬进结果类型 `R` |
| [`or_else`](or_else.md) | **可以不同**：_出错_ 分支的旧错误码被 `f` 消费，`R` 由 `f` 或 `R(std::in_place, …)` 直接构造，不需要搬运旧错误码 |
| [`match`](match.md) / [`value_or_else`](value_or_else.md) | 结果是普通值而不是 `ec_optional`，不涉及 |

**为什么变换错误码类型需要 constexpr 映射**：`ec_optional` 用 `no_error` 哨兵表示「无错」，而新错误码类型的 `no_error` 无法从新类型本身得知（`std::expected` 有独立的判别标志，所以不需要这一信息）。因此 `transform_error` / `bimap` 把新哨兵定义为**映射在 `no_error` 上的像**，即 `new_no_error = f(no_error)` ，并要求它在编译期可求值。这同时表达了类型论上的要求：错误码映射必须是**带基点类型（pointed type）之间的映射**——把「无错」映到「无错」。

若映射无法在常量表达式中求值（例如需要捕获运行时状态），请用 [`match`](match.md) 显式构造目标 `ec_optional` ，或用 [`or_else`](or_else.md) 消费错误码。

## 值类别

所有单子操作与 [`value_or_else`](value_or_else.md) 都有 `&`、`const &`、`&&`、`const &&` 四个重载，它们的区别在于把所含值以什么值类别交给函数对象：

 - `&` 以 `T&` 传入，`const &` 以 `const T&` 传入：复制所含值。
 - `&&` 以 `T&&` 传入，并把所含值从 `*this` 移出（`*this` 保持原有状态，其后的值是移动后的状态）。
 - `const &&` 以 `const T&&` 传入：由于值带 const，仍然复制。

因此对仅可移动的 `T` ，只有 `&&` 重载可用，例如 `std::move(opt).value_or_else(f)` 。

