# `Yc::ec_optional<T,ErrorCode,no_error_value>::~ec_optional`

```C++
constexpr ~ec_optional()requires (std::is_trivially_destructible_v<T>) = default; //(1)
```

```C++
constexpr ~ec_optional()requires (!std::is_trivially_destructible_v<T>); //(2)
```

[析构函数](https://zh.cppreference.com/w/cpp/language/destructor)。 如果对象 _含值_ ，销毁保有值。

否则，不做任何事。

如果 [`std::is_trivially_destructible_v<T>`](https://zh.cppreference.com/w/cpp/types/is_destructible) 为 `true` ，那么析构函数[平凡](https://zh.cppreference.com/w/cpp/language/destructor#Trivial_destructor)：此时被选中的是平凡析构的 (1) 。

## 注释

析构函数是一组 [_前瞻析构函数_ (prospective destructor)](https://zh.cppreference.com/w/cpp/language/destructor) ：`requires` 约束恰好使 (1) 与 (2) 中的一个成为该类的 _被选中析构函数_ （[P0848R3](https://wg21.link/p0848r3)）。由于 (1) 与 (2) 的约束互补，任何实例化都恰好选中一个，不存在无析构函数的情形。
