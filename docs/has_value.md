# `Yc::ec_optional<T,ErrorCode,no_error_value>::operator bool`,`Yc::ec_optional<T,ErrorCode,no_error_value>::has_value`,`Yc::ec_optional<T,ErrorCode,no_error_value>::is_error`

```C++
constexpr explicit operator bool()const noexcept;
```

```C++
constexpr bool has_value()const noexcept;
```

```C++
constexpr bool is_error()const noexcept;
```

检查 `*this` 是否 _含值_ 或 _出错_ 。`has_value` 在 _含值_ 时返回 `true`，`is_error` 在 _出错_ 时返回 `true`（即 `!has_value()`）。

## 参数

（无）

## 返回值

`has_value` ：如果 _含值_ ，则返回 `true` ，如果 _出错_ ，则返回 `false` 。

`is_error` ：如果 _出错_ ，则返回 `true` ，如果 _含值_ ，则返回 `false` 。
