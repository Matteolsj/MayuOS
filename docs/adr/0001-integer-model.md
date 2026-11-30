# ADR-0001: Fixed-width integer model

- **Status:** Accepted
- **Date:** 2026-11-30

## Context

Mayu needs a well-defined integer model that behaves consistently across different host architectures and C implementations.

Using the host C `int` type would make the language's integer width depend on the target platform. It would also blur the distinction between the range of values supported by the language and the range used internally by the compiler while parsing literals.

A particular edge case is the minimum signed 32-bit value, `-2147483648`. Its positive magnitude, `2147483648`, is one greater than the maximum signed 32-bit value.

## Decision

Mayu's standard signed integer type is a fixed-width 32-bit integer (`int32`), with the range:

- Minimum: `-2147483648`
- Maximum: `2147483647`

This language-level range is independent of the host platform's C `int` width.

During parsing, integer literal magnitudes are stored in the AST using C's `uintmax_t`. This allows the parser to represent the magnitude `2147483648`, which is needed to parse the expression `-2147483648` before semantic validation.

The use of `uintmax_t` inside the compiler does **not** make larger values valid `int32` values in Mayu. The semantic analysis phase is responsible for checking whether a literal or expression is valid under the language's integer rules.

## Consequences

- Mayu programs have a predictable 32-bit signed integer range on every target.
- The compiler must not use the host `int` range as the definition of Mayu's integer range.
- The parser can represent the magnitude needed for the minimum `int32` value.
- Semantic analysis must reject integer literals that cannot be represented according to Mayu's rules.
- The exact rules for arithmetic overflow, division edge cases, and any future integer conversions still need to be specified separately.

## Notes

When implementing range checks in C, avoid negating `INT32_MIN` directly: its positive counterpart is not representable as an `int32_t` value.
