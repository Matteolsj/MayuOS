# ADR-0002: Hand-written recursive descent parser

- **Status:** Accepted
- **Date:** 2026-11-30

## Context

After tokenization, Mayu needs a parser that checks whether the token stream follows the language grammar and builds an Abstract Syntax Tree (AST).

The compiler is currently small, and its grammar is being developed incrementally. A parser architecture that is easy to understand, test, and extend is preferable to introducing a parser generator at this stage.

## Decision

Mayu uses a hand-written recursive descent parser.

Each grammar rule is represented by a dedicated parsing function. The current expression grammar is organized into precedence levels:

```text
expression → term (("+" | "-") term)*
term       → unary (("*" | "/") unary)*
unary      → ("+" | "-") unary | primary
primary    → INTEGER | "(" expression ")"
```

The parser uses loops for left-associative binary operators and recursion for prefix unary operators. Parenthesized expressions recursively invoke the expression parser.

The parser reports syntax errors and returns failure when it cannot produce a valid expression. The public parser entry point also checks that the complete input has been consumed, apart from the end-of-file token.

## Consequences

- The grammar maps directly to C functions, making the parser relatively straightforward to read and debug.
- Operator precedence and associativity are explicit in the grammar structure.
- New grammar constructs can be added incrementally by introducing or extending parsing functions.
- Grammar changes may require corresponding changes to the parser implementation and its tests.
- Error recovery is currently limited: the parser stops when it encounters a syntax error rather than attempting to continue parsing later constructs.
- The parser is currently focused on expressions; statements, declarations, and other language constructs can be added as the language specification evolves.

## Notes

This ADR records the current parser architecture. It does not prevent replacing or substantially redesigning the parser later if the grammar becomes significantly more complex.
