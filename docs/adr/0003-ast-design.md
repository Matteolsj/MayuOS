# ADR-0003: Tagged-union AST nodes and explicit ownership

- **Status:** Accepted
- **Date:** 2026-11-30

## Context

The parser needs a representation for the syntactic structure of Mayu programs. The representation should be straightforward to manipulate in C, should distinguish different kinds of syntax nodes, and should have a clear memory-management model.

The current expression grammar produces integer literals, unary expressions, and binary expressions.

## Decision

Mayu represents syntax using heap-allocated AST nodes. Each node has a node-kind tag (`AstNodeType`) and a C `union` containing the data associated with that kind.

The current node kinds are:

- `AST_INTEGER`, which stores an integer literal magnitude;
- `AST_UNARY`, which stores a unary operator and an operand;
- `AST_BINARY`, which stores a binary operator and left and right operands.

Operator kinds are represented by separate enums (`AstOperator` and `AstUnaryOperator`). Child expressions are referenced through `AstNode*` pointers.

The AST is treated as an owning tree rather than a graph with shared subtrees:

- A successfully created unary node takes ownership of its operand.
- A successfully created binary node takes ownership of its left and right children.
- If node allocation fails, ownership of the child nodes remains with the caller.
- `ast_free()` recursively frees a node and its owned descendants.

Integer literal magnitudes are currently stored as `uintmax_t`. The language-level integer range is defined separately by [ADR-0001](0001-integer-model.md).

## Consequences

- The node-kind tag determines which member of the union is valid.
- Adding a new syntax node generally requires updating the node-kind enum, the union, constructors, destruction logic, and AST tests.
- Recursive destruction gives the AST a simple ownership model as long as nodes do not share children.
- Parser code must handle allocation failures carefully and free any children that have not yet been transferred to a successfully allocated parent node.
- Future language features, such as variables, declarations, and statements, will require additional AST node kinds and associated data.

## Notes

The AST currently models the syntax needed by the expression parser. It is not yet a complete representation of the future Mayu language. Each node stores the source line and column of its integer literal or operator so semantic diagnostics can identify the relevant expression location. A future source manager may extend this representation with file identifiers and source spans.
