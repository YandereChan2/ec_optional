# `Yc::ec_optional<T,ErrorCode,no_error_value>::error`

```C++
constexpr ErrorCode& error() & noexcept; //(1)
```

```C++
constexpr const ErrorCode& error()const & noexcept; //(2)
```

```C++
constexpr ErrorCode&& error() && noexcept; //(3)
```

```C++
constexpr const ErrorCode&& error()const && noexcept; //(4)
```

返回存储的错误码的引用（和类型的右投影）。调用前置条件是 `*this` _出错_ ，即 `!has_value()`；若 `*this` _含值_ 则[行为未定义](https://zh.cppreference.com/w/cpp/language/ub)。

与 [`error_code()`](error_code.md) 不同，本函数返回**引用**而非按值拷贝，因此可以修改存储的错误码。

## 参数

（无）

## 返回值

存储的错误码的引用（值类别随 `*this` 的值类别）。
