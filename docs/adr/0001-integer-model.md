# ADR-0001: Fixed-width integer model and checked arithmetic

- **Status:** Accepted
- **Date:** 2026-11-30

## Context

Mayu needs a well-defined integer model that behaves consistently across different host architectures and C implementations.

Using the host C `int` type would make the language's integer width depend on the target platform. It would also blur the distinction between the range of values supported by the language and the range used internally by the compiler while parsing literals.

A particular edge case is the minimum signed 32-bit value, `-2147483648`. Its positive magnitude, `2147483648`, is one greater than the maximum signed 32-bit value.

Mayu also needs predictable arithmetic behavior. Silent integer overflow can hide bugs, while behavior that changes between debug and release builds makes programs harder to reason about.

## Decision

Mayu's standard signed integer type is a fixed-width 32-bit integer (`int32`), with the range:

- Minimum: `-2147483648`
- Maximum: `2147483647`

This language-level range is independent of the host platform's C `int` width.

During parsing, integer literal magnitudes are stored in the compiler's AST using C's `uintmax_t`. This allows the parser to represent the magnitude `2147483648`, which is needed to parse the expression `-2147483648` before semantic validation. This internal representation does **not** make larger values valid `int32` values in Mayu. The semantic analysis phase is responsible for validating literals and expressions.

Mayu uses checked arithmetic by default:

- An arithmetic operation must never silently wrap around.
- If an arithmetic error is provable while compiling a constant expression, the compiler must reject that expression.
- If an arithmetic error depends on runtime values and cannot be established at compile time, the operation must trigger a runtime trap when the error occurs.
- These rules are identical in debug and release builds.

The checked operations include addition, subtraction, multiplication, unary negation, and integer division. Division by zero is also an error. Signed integer division truncates toward zero. The exceptional division `INT32_MIN / -1` is an overflow.

For the current expression language, a constant expression is an expression composed only of integer literals, parentheses, and the supported unary and binary arithmetic operators. The compiler must evaluate such expressions using checked `int32` semantics. This definition can be extended when Mayu gains named constants and additional expression forms.

The magnitude `2147483648` is accepted only when it is the operand of unary negation, yielding `INT32_MIN`. It is not a valid standalone positive `int32` value.

## Consequences

- Mayu programs have a predictable 32-bit signed integer range on every target.
- The compiler must not use the host C `int` range as the definition of Mayu's integer range.
- The parser can represent the magnitude needed for the minimum `int32` value.
- Semantic analysis must reject out-of-range literals and constant expressions whose arithmetic overflows or divides by zero.
- Runtime code must check arithmetic operations whose validity depends on runtime values and trap on overflow or division by zero.
- Debug and release builds must have the same arithmetic semantics.
- The implementation must avoid relying on C signed-overflow behavior when implementing Mayu arithmetic.
- The exact trap-reporting mechanism and any future explicit wrapping-arithmetic operations remain to be specified separately.

## Notes

When implementing range checks in C, avoid negating `INT32_MIN` directly: its positive counterpart is not representable as an `int32_t` value. Use a wider or unsigned representation for intermediate checks where necessary.
