# TK-Language Architecture

## 1. Overview

TK-Language is a programming language and compiler developed as part of the Toolchain Kit Initiative (TKI).

The compiler is implemented in C++20 and follows a modular architecture that separates source processing, semantic analysis, intermediate representation, and static analysis.

The architecture is designed around the following principles:

- **Modularity:** Compiler components have clearly defined responsibilities.
- **Separation of concerns:** Different compilation stages handle different aspects of program processing.
- **Explicit representations:** Source code, syntax structures, types, and intermediate instructions use dedicated data models.
- **Static analysis:** Program correctness and memory safety are analyzed before execution.
- **Extensibility:** Individual components should be able to evolve without requiring unnecessary modifications to unrelated subsystems.

The compiler currently consists of three primary architectural subsystems:

1. Frontend (`tkc_frontend`)
2. Static Analysis (`tkc_static_analysis`)
3. IR Middleend (`tkc_ir_middleend`)

Some parts of the intended compilation pipeline are still under development.

---

## 2. High-Level Architecture

The compiler is organized into three major subsystems.

```text
                    TK-Language Source
                            |
                            v
                  +-------------------+
                  |     Frontend      |
                  |                   |
                  |   SourceLoader    |
                  |      Lexer        |
                  |      Parser       |
                  |       AST         |
                  +-------------------+
                            |
                            v
                  +-------------------+
                  |  Static Analysis  |
                  |                   |
                  | Semantic Analyzer |
                  |    Type System    |
                  |   Symbol Table    |
                  |                   |
                  |    Safetifier     |
                  |    CFG Analysis   |
                  |   Data Flow       |
                  +-------------------+
                            |
                            v
                  +-------------------+
                  |    IR Middleend   |
                  |                   |
                  |     IRModule      |
                  |     IRBuilder     |
                  |   Basic Blocks    |
                  |   Instructions    |
                  +-------------------+
                            |
                            v
                  +-------------------+
                  |   Future Backend  |
                  |                   |
                  |  Code Generation  |
                  +-------------------+
```

The diagram represents the intended architectural organization, not a fully integrated execution pipeline.

The current implementation contains the individual foundations of these systems, while some connections between compilation stages remain under development.

---

## 3. Repository Structure

The compiler implementation is located in the `compiler/` directory.

```text
compiler/
|
+-- tkc_frontend/
|   |
|   +-- ast/
|   |   +-- ast.hxx
|   |   +-- exprs.hxx
|   |   +-- stmts.hxx
|   |
|   +-- common/
|   |   +-- file/
|   |   +-- getSource/
|   |   +-- sourcepos.hxx
|   |
|   +-- lexer/
|   |   +-- lexer.cxx
|   |   +-- lexer.hxx
|   |   +-- tokens.hxx
|   |
|   +-- parser/
|       +-- memory.cxx
|       +-- parser.cxx
|       +-- parser.hxx
|
+-- tkc_static_analysis/
|   |
|   +-- semantic/
|   |   +-- Type/
|   |   +-- analyzer/
|   |   +-- symbol/
|   |   +-- symboltable/
|   |
|   +-- safetifier/
|       |
|       +-- CFG/
|       |   +-- analysis/
|       |   |   +-- dataflow/
|       |   |       +-- solver/
|       |   |
|       |   +-- engine/
|       |   +-- errors/
|       |
|       +-- analyses/
|       |   +-- borrow/
|       |   |   +-- MemoryModel/
|       |   |
|       |   +-- uaf/
|       |
|       +-- state/
|
+-- tkc_ir_middleend/
    |
    +-- ir/
        +-- ir.cxx
        +-- ir.hxx
        +-- irfuncs.hxx
        +-- allocfree.cxx
```

The `tests/` directory contains compiler tests, while `docs/` contains technical documentation for individual components.

---

## 4. Frontend Architecture

The frontend is responsible for reading source files, processing lexical structures, parsing language syntax, and constructing the Abstract Syntax Tree.

Its implementation is located in:

`compiler/tkc_frontend/`

### 4.1 Source Loading

**Location:** `common/getSource/`

The SourceLoader handles source file loading and dependency expansion.

Its responsibilities include:

- Reading source files.
- Processing `inc` directives.
- Resolving `use` directives.
- Loading standard library modules.
- Recursively expanding imported source files.
- Detecting circular dependencies.
- Limiting recursive inclusion depth.

The SourceLoader uses the Lexer to tokenize loaded files and produces a token stream for subsequent parsing.

The standard library is resolved through a platform-dependent library root.

### 4.2 Lexer

**Location:** `lexer/`

The Lexer converts source code into a sequence of tokens.

Each token contains:

- `TokenType` — token category.
- `lexeme` — textual representation.

The Lexer is responsible for recognizing:

- Keywords.
- Identifiers.
- Numeric literals.
- String and character literals.
- Operators.
- Punctuation.
- Comments and whitespace.

The resulting token sequence ends with an EOF token.

The Lexer does not construct syntax trees or perform semantic validation. Its responsibility is limited to lexical analysis.

### 4.3 Parser

**Location:** `parser/`

The Parser implements recursive descent parsing.

It consumes the token stream produced by the frontend and constructs an Abstract Syntax Tree.

The parser contains separate routines for:

- Declarations.
- Function declarations.
- Variable declarations.
- Statements.
- Expressions.
- Function calls.
- Type parsing.
- Memory allocation expressions.

Expression parsing is organized into precedence levels, including logical, comparison, arithmetic, unary, and call expressions.

The Parser produces a `program` structure containing the parsed statements.

### 4.4 Abstract Syntax Tree

**Location:** `ast/`

The AST represents the structural organization of a TK-Language program.

It is divided into two primary hierarchies.

**Expression hierarchy**

All expressions inherit from `Expr`.

Current expression nodes include:

- `LiteralExpr`
- `VariableExpr`
- `BinaryExpr`
- `UnaryExpr`
- `groupingExpr`
- `assignmentExpr`
- `callExpr`
- `newExpr`
- `delExpr`

**Statement hierarchy**

All statements inherit from `stmt`.

Current statement nodes include:

- `Blockstmt`
- `Ifstmt`
- `varDeclStmt`
- `whileStmt`
- `expressionstmt`
- `forStmt`
- `returnstmt`
- `fnstmt`

AST nodes are managed through `std::unique_ptr`, providing explicit ownership and automatic lifetime management.

The AST also contains `typeinfo`, which represents source-level type information, including:

- Base type.
- Pointer depth.
- Reference information.

The AST acts as the frontend's structural representation of the program.

---

## 5. Static Analysis Architecture

**Location:** `compiler/tkc_static_analysis/`

Static analysis is responsible for validating program correctness and analyzing potentially unsafe behavior.

The subsystem currently contains two major components:

1. Semantic Analysis.
2. Safetifier.

### 5.1 Semantic Analyzer

**Location:** `semantic/`

The Semantic Analyzer processes the AST and checks whether the program satisfies the language's semantic rules.

Its responsibilities include:

- Type checking.
- Variable declaration validation.
- Function validation.
- Expression validation.
- Return type checking.
- Scope management.
- LValue validation.
- Control-flow-related semantic checks.

The main entry point is:

`analyzer::mainanalyzer(const program& ast)`

The analyzer traverses AST nodes and validates expressions and statements.

### 5.2 Type System

**Location:** `semantic/Type/`

The Type System provides the internal representation of TK-Language types.

The current `Type` structure supports:

- Integer.
- Floating-point.
- Character.
- Boolean.
- Void.
- String.
- Null pointer.
- Invalid type.

It also represents pointer and reference information.

The type system provides operations for:

- Pointer construction.
- Reference construction.
- Type comparison.
- Value type resolution.
- Type compatibility.
- Type-to-string conversion.

The Type System is used by the Semantic Analyzer to validate expressions and declarations.

### 5.3 Symbol Table

**Location:** `semantic/symbol/` and `semantic/symboltable/`

The Symbol Table stores information about declared symbols.

Its implementation uses a stack of scopes, with each scope containing a mapping between symbol names and symbol information.

The main operations include:

- `enterscope()` — creates a new scope.
- `exitscope()` — leaves the current scope.
- `declare()` — registers a symbol.
- `lookup()` — searches for a symbol across available scopes.
- `lookupcurrent()` — searches only the current scope.

This structure allows nested blocks and functions to maintain separate symbol visibility.

---

## 6. Safetifier Architecture

**Location:** `compiler/tkc_static_analysis/safetifier/`

Safetifier is TK-Language's built-in static safety-analysis subsystem.

Its purpose is to analyze program behavior and identify potentially unsafe operations before execution.

The long-term design includes analysis of:

- Use-after-free.
- Double-free.
- Dangling pointers.
- Memory leaks.
- Invalid pointer operations.
- Borrowing violations.
- Other memory-related safety problems.

Safetifier operates on intermediate representation structures through its CFG and dataflow infrastructure.

### 6.1 Memory State Model

**Location:** `safetifier/state/`

The memory model represents the state of allocations and pointers during static analysis.

The main structure is `MemoryState`.

It contains:

- Allocation information.
- Pointer information.
- Allocation identifiers.
- Allocation state tracking.

Allocation states include:

- `LIVE`
- `FREED`
- `MAYBE_FREED`
- `ESCAPED`
- `UNKNOWN`

Pointer states include:

- `NULLPTR`
- `VALID`
- `DANGLING`
- `UNKNOWN`

The memory model provides operations for:

- Creating allocations.
- Freeing allocations.
- Binding pointers to allocations.
- Copying pointer information.
- Assigning null pointer states.
- Resolving pointer states.

This model provides the foundation for subsequent memory safety analyses.

### 6.2 Control Flow Graph

**Location:** `safetifier/CFG/`

The CFG subsystem represents the control flow of an IR function.

Its primary structures are:

- `control_flow_graph`
- `basic_block`
- `edge`

The CFG builder converts an `IRFunction` into a graph containing basic blocks and control-flow edges.

Supported edge types include:

- `NORMAL`
- `TRUE_BRANCH`
- `FALSE_BRANCH`

The graph also stores analysis information associated with individual blocks.

The CFG provides graph traversal operations, including:

- Successor lookup.
- Predecessor lookup.
- Reachability analysis.
- Entry and exit block identification.
- Reverse postorder traversal.

The graph references its original `IRFunction` without owning it. Therefore, the IR function must remain alive while the graph is being used.

### 6.3 Data Flow Analysis

**Location:** `safetifier/CFG/analysis/dataflow/`

Data Flow Analysis propagates memory information through the control-flow graph.

Each basic block maintains two analysis states:

- `IN` — memory state entering the block.
- `OUT` — memory state leaving the block.

Transfer functions process IR instructions and calculate their effects on memory state.

The current implementation contains transfer operations for allocation, deallocation, assignment, and pointer-related operations.

### 6.4 Data Flow Solver

**Location:** `safetifier/CFG/analysis/dataflow/solver/`

`DataFlowSolver` implements an iterative worklist-based analysis algorithm.

Its general operation is:

1. Initialize the entry block with an initial memory state.
2. Obtain a reverse postorder traversal of reachable blocks.
3. Add blocks to the worklist.
4. Merge predecessor output states.
5. Apply block transfer functions.
6. Compare the resulting state with the previous output state.
7. Revisit successor blocks when the output state changes.
8. Continue until the worklist becomes empty.

This allows memory information to propagate across branches and loops until the analysis reaches a stable state.

### 6.5 Memory State Merging

`MemoryStateMerger` combines memory states originating from different control-flow paths.

It is particularly important when multiple branches converge into a single basic block.

The merging process combines allocation and pointer information while preserving uncertainty where different execution paths produce different states.

For example, an allocation that is live on one path and freed on another can become `MAYBE_FREED` after merging.

### 6.6 Use-After-Free Analysis

**Location:** `safetifier/analyses/uaf/`

The UAF analysis evaluates pointer and allocation states to identify invalid memory operations.

The current implementation defines results including:

- `SAFE`
- `USE_AFTER_FREE`
- `DOUBLE_FREE`
- `POSSIBLE_UAF`
- `UNKNOWN`

Its analysis interface includes operations for:

- Pointer dereference validation.
- Pointer usage validation.
- Pointer resolution.
- Deallocation analysis.
- Function call analysis.
- Return analysis.
- Instruction analysis.

### 6.7 Borrow Analysis

**Location:** `safetifier/analyses/borrow/`

The Borrow subsystem contains an initial memory model for representing borrowing relationships.

Its current data structures include:

- `BorrowKind`
- `BorrowInfo`
- `borrowState`

Borrow kinds include:

- `SHARED`
- `MUTABLE`

`BorrowInfo` tracks the borrowing variable, target allocation, borrow kind, and optional origin variable.

This provides a foundation for implementing borrowing rules and mutable borrowing validation.

The complete borrow-checking system is still under development.

---

## 7. Intermediate Representation Architecture

**Location:** `compiler/tkc_ir_middleend/ir/`

The IR subsystem provides an intermediate representation for compiler operations.

Its purpose is to represent program operations independently of their original source syntax.

### 7.1 IR Structure

The main IR structures are:

- `IRModule`
- `IRFunction`
- `BasicBlock`
- `IRInstruction`
- `IRValue`

Their relationship is:

```text
IRModule
   |
   +-- IRFunction
          |
          +-- Parameters
          |
          +-- BasicBlock
                 |
                 +-- IRInstruction
                        |
                        +-- Operands
                        +-- Result
                        +-- Targets
```

### 7.2 IR Types

The current IR type system includes:

- `VOID`
- `I8`
- `I16`
- `I32`
- `I64`
- `F32`
- `F64`
- `PTR`

IR values are identified by numeric IDs and carry an associated IR type.

### 7.3 IR Instructions

The current instruction set includes:

| Category | Instructions |
|---|---|
| Arithmetic | `ADD`, `SUB`, `MUL`, `DIV` |
| Memory | `LOAD`, `STORE` |
| Allocation | `ALLOC`, `FREE` |
| Functions | `CALL`, `RET` |
| Control flow | `JMP`, `BR` |
| Constants | `CONST` |

Instructions may contain:

- An optional result.
- Operand values.
- Branch targets.
- Constant values.
- Callee information.

### 7.4 IRBuilder

`IRBuilder` provides an interface for constructing IR modules.

Its responsibilities include:

- Creating functions.
- Finding functions.
- Creating basic blocks.
- Managing the current function and insertion point.
- Generating unique IR values.
- Emitting instructions.
- Generating arithmetic operations.
- Generating memory operations.

The IRBuilder also provides IR validation infrastructure.

The current repository contains the IR representation and builder implementation. A complete AST-to-IR lowering pipeline is not yet present.

---

## 8. Backend Architecture

**Status: Planned**

The backend is intended to transform intermediate representation into target-specific machine code.

The planned architecture includes support for:

- x86_64.
- ARM64.

The backend should consume IR rather than directly processing frontend-specific AST structures.

This separation allows target-specific code generation to evolve independently from lexical analysis, parsing, and semantic validation.

Code generation is not currently implemented in the repository.

---

## 9. Compilation Pipeline

The intended compilation process can be represented as follows:

```text
Source Files
     |
     v
SourceLoader
     |
     v
Lexer / Token Stream
     |
     v
Parser
     |
     v
Abstract Syntax Tree
     |
     v
Semantic Analysis
     |
     v
Intermediate Representation
     |
     v
Safetifier
     |
     v
Code Generation
     |
     v
Target Executable
```

The diagram describes the intended overall process.

The current implementation already contains the frontend, semantic analysis, IR construction infrastructure, and Safetifier foundations. Their complete orchestration into one end-to-end compiler pipeline remains a development task.

---

## 10. Build System

TK-Language uses CMake as its build system.

Current build requirements:

- CMake 3.20 or newer.
- C++20-compatible compiler.
- GCC/G++ or another compatible C++ compiler.

The root `CMakeLists.txt` defines the compiler target and its source files.

CTest is used for test registration.

The current test configuration includes a dedicated Lexer test target.

Additional component-level and integration tests can be introduced as the corresponding subsystems mature.

---

## 11. Testing Architecture

**Location:** `tests/`

Tests are maintained separately from the compiler implementation.

The current repository includes Lexer tests.

The intended testing structure should cover:

- Lexical analysis.
- Parsing.
- AST construction.
- Semantic validation.
- Type compatibility.
- IR construction and validation.
- CFG construction.
- Dataflow propagation.
- Memory state transitions.
- Safetifier diagnostics.

Regression tests should accompany fixes to previously identified compiler issues.

---

## 12. Architectural Principles

The following principles guide the development of TK-Language.

### 12.1 Component Responsibility

Each subsystem should maintain a clear responsibility.

Components should expose interfaces appropriate to their role rather than depending on unrelated internal implementation details.

### 12.2 Representation Separation

Source-level syntax, semantic types, and intermediate instructions should remain distinct representations.

The AST should not be treated as a replacement for IR, and IR should not depend unnecessarily on frontend-specific implementation details.

### 12.3 Explicit State Management

Analysis systems should represent relevant program state explicitly.

This is particularly important for memory analysis, where allocation and pointer states must be tracked across different control-flow paths.

### 12.4 Analysis Correctness

Static analysis should preserve its intended correctness guarantees.

Changes to Safetifier must be evaluated against the possibility of incorrectly accepting unsafe programs or rejecting valid programs.

### 12.5 Extensibility

New language features should be designed with their impact on the existing compiler architecture in mind.

A language feature may require coordinated changes across multiple subsystems.

### 12.6 Architectural Consistency

Existing architectural decisions should be preserved unless there is a clear technical reason to change them.

Large structural modifications should be evaluated before implementation.

---

## 13. Future Development

The long-term architectural direction includes:

- Completing the frontend and semantic infrastructure.
- Integrating AST processing with IR construction.
- Expanding IR validation and instruction support.
- Developing the Safetifier analysis framework.
- Completing borrow analysis.
- Implementing resource control through Limits.
- Developing the Temp mechanism.
- Designing and implementing ODS.
- Implementing target-specific code generation.
- Expanding the standard library.
- Developing the bootstrapping process.
- Progressing toward a self-hosting compiler.

These are development goals rather than claims about currently available functionality.

---

## 14. Related Documentation

Additional technical information is available in:

- `README.md` — project overview and development status.
- `CONTRIBUTING.md` — contribution guidelines.
- `docs/ast/` — AST documentation.
- `docs/lexer/` — lexical analysis documentation.
- `docs/safetifier/CFG/` — CFG and dataflow documentation.
- `eco.toml` — project metadata and component status.

---

**TK-Language — Toolchain Kit Initiative**