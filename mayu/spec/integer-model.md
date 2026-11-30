# Integer model

This document specifies Mayu's integer type and arithmetic behavior.

## 1. Integer type

Mayu's standard integer type is `int32`, a signed 32-bit integer with the inclusive range:

- Minimum: `-2147483648` (`-2^31`)
- Maximum: `2147483647` (`2^31 - 1`)

The range is defined by the Mayu language and does not depend on the host machine or the width of C's `int` type.

## 2. Integer literals

The current lexer recognizes decimal integer literals as sequences of decimal digits.

A positive integer literal must not exceed `2147483647`.

The magnitude `2147483648` is a special case: it is permitted only as the operand of unary negation, so that the expression `-2147483648` represents the minimum `int32` value. It is not valid as a standalone positive value. Larger magnitudes are invalid.

Examples:

```mayu
42             // valid
2147483647     // valid
2147483648     // invalid: outside the int32 range
-2147483648    // valid: minimum int32 value
-2147483649    // invalid: outside the int32 range
```

The compiler may use a wider or unsigned internal representation while parsing literals. That implementation detail does not change the values permitted by the language.

## 3. Checked arithmetic

Mayu uses checked arithmetic by default. Arithmetic must not silently wrap around and must not rely on undefined behavior.

The following operations are checked:

- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*`)
- Unary negation (`-`)
- Integer division (`/`)

An operation overflows when its mathematical result cannot be represented as an `int32` value.

Integer division truncates toward zero. Division by zero is an arithmetic error. The operation `-2147483648 / -1` is also an overflow because its mathematical result is outside the `int32` range.

## 4. Compile-time errors and runtime traps

Mayu distinguishes errors that can be established while compiling from errors that depend on runtime values.

### 4.1 Constant expressions

For the current expression language, a constant expression is composed only of integer literals, parentheses, and supported unary or binary arithmetic operators.

The compiler must evaluate constant expressions using checked `int32` semantics. If such an expression overflows or divides by zero, compilation must fail and no executable may be produced from that compilation.

Examples:

```mayu
2147483647 + 1       // compile-time error
10 / 0               // compile-time error
-(-2147483648)       // compile-time error: negation overflows
-2147483648 / -1     // compile-time error: division overflows
```

### 4.2 Runtime values

When an operation's validity depends on values that are not known at compile time, the generated program must check the operation at runtime.

If the operation overflows or divides by zero, it must trigger a runtime trap. Execution must not continue as though the operation had produced a valid `int32` result.

Examples (assuming `x` and `y` are runtime values):

```mayu
x + 1    // trap if the result is outside the int32 range
x / y    // trap if y is zero, or if x / y overflows
```

The compiler is not required by this specification to prove every possible property of arbitrary runtime expressions. Additional static analysis may diagnose more cases, but it must not weaken the required runtime checks.

## 5. Build-mode consistency

Arithmetic behavior must be identical in debug and release builds. Optimization settings must not change whether an operation overflows, wraps, or traps.

## 6. Not yet specified

The following details are intentionally left for future specification work:

- The exact runtime trap mechanism and diagnostic format.
- Whether Mayu will provide explicit wrapping-arithmetic operators or functions.
- How constant evaluation will extend to named constants, variables with compile-time-known values, and future language constructs.
