<div align="center">
  <img src="assets/tk-logo.png" alt="TK-Language Logo" width="220">TK-Language

A programming language and compiler built as part of the Toolchain Kit Initiative.

  <p>
    <a href="https://github.com/r4351546-source/TK-language/stargazers"><img src="https://img.shields.io/github/stars/r4351546-source/TK-language?style=for-the-badge&logo=github&label=Stars" alt="Stars"></a>
    <a href="https://github.com/r4351546-source/TK-language/forks"><img src="https://img.shields.io/github/forks/r4351546-source/TK-language?style=for-the-badge&logo=github&label=Forks" alt="Forks"></a>
    <a href="https://github.com/r4351546-source/TK-language/issues"><img src="https://img.shields.io/github/issues/r4351546-source/TK-language?style=for-the-badge&logo=github&label=Issues" alt="Issues"></a>
    <a href="https://github.com/r4351546-source/TK-language/pulls"><img src="https://img.shields.io/github/issues-pr/r4351546-source/TK-language?style=for-the-badge&logo=github&label=Pull%20Requests" alt="Pull Requests"></a>
  </p>
  <p>
    <img src="https://img.shields.io/github/license/r4351546-source/TK-language?style=for-the-badge" alt="License">
    <img src="https://img.shields.io/github/languages/top/r4351546-source/TK-language?style=for-the-badge" alt="Top Language">
    <img src="https://img.shields.io/github/last-commit/r4351546-source/TK-language?style=for-the-badge" alt="Last Commit">
  </p>  <p>
    <a href="https://tkifoundation.vercel.app/">TKI Foundation</a> •
    <a href="ARCHITECTURE.md">Architecture</a> •
    <a href="CONTRIBUTING.md">Contributing</a> •
    <a href="LICENSE">License</a>
  </p>  <p><i>Build the tools. Define the infrastructure. Shape the future.</i></p>
</div>---

Table of Contents

- "Introduction" (#introduction)
- "Project Philosophy" (#project-philosophy)
- "Current Implementation" (#current-implementation)
- "Language Concepts" (#language-concepts)
  - "Safetifier" (#1-safetifier)
  - "Limits" (#2-limits)
  - "Temp" (#3-temp)
  - "ODS" (#4-ods--object-data-structures)
- "Basic Syntax" (#basic-syntax)
- "Compiler Architecture" (#compiler-architecture)
- "Development Roadmap" (#development-roadmap)
- "Building" (#building)
- "Issues and Contributions" (#issues-and-contributions)
- "Repository Navigation" (#repository-navigation)
- "The Language Speaks" (#the-language-speaks)
- "Part of TKI" (#part-of-tki)
- "License" (#license)

---

Introduction

TK-Language is an independent programming language and compiler developed under the Toolchain Kit Initiative (TKI).

The project aims to create a language that combines low-level programming capabilities, explicit memory management, static analysis, resource control, and a modular compilation architecture.

Rather than relying entirely on external tools to enforce program safety and resource restrictions, TK-Language is designed around the idea of integrating these mechanisms directly into the language and its compiler.

Its long-term direction includes several distinctive concepts:

- Safetifier — static safety analysis and memory verification.
- Limits — compile-time resource restrictions.
- Temp — control over compilation and function execution phases.
- ODS (Object Data Structures) — an alternative approach to organizing data and responsibilities.

These concepts are intended to work together as parts of a unified language ecosystem.

TK-Language is currently under active development. Its compiler already contains the foundations of several major subsystems, while some language concepts remain in the design and implementation stages.

Project Philosophy

TK-Language follows several core ideas:

1. Safety through static analysis

Potentially unsafe behavior should be identified before a program is allowed to execute.

2. Explicit resource management

Developers should be able to define resource restrictions instead of relying exclusively on runtime monitoring.

3. Modular architecture

Compiler components should have clearly defined responsibilities and be capable of evolving independently.

4. Control and predictability

The language should provide developers with meaningful control over memory, resources, and program behavior.

5. Independent infrastructure

TK-Language is not intended to be merely a syntax layer over another compiler. Its goal is to develop its own compilation infrastructure and eventually its own ecosystem.

---

Current Implementation

The TK-Language compiler is called "tkc" and is implemented in C++20.

The repository currently contains the following components:

Component| Description| Status
SourceLoader| Source files and dependency loading| Implemented foundation
Lexer| Tokenization| Implemented
Parser| Recursive descent parser| Implemented foundation
AST| Abstract Syntax Tree| Implemented
Semantic Analyzer| Semantic validation| Implemented foundation
Type System| Types, pointers and references| Implemented foundation
Memory Operations| Initial "new" and "delete" support| Implemented foundation
Safetifier| Memory-state and analysis infrastructure| In development
IR| Intermediate Representation| Implemented foundation
IRBuilder| IR construction infrastructure| Implemented foundation
Code Generation| Target-specific machine code generation| Planned

The current implementation is the foundation for the larger language architecture.

Important: The presence of a component in the compiler does not necessarily mean that its complete functionality or integration is finished.

---

Language Concepts

The following concepts describe the intended direction of TK-Language. They are design goals and planned capabilities, not a claim that every feature is already available in the compiler.

1. Safetifier

Safetifier is a built-in static analysis subsystem of TK-Language.

Its primary purpose is to analyze a program and identify potentially unsafe behavior before compilation is allowed to finish.

The intended system focuses on detecting:

- Undefined Behaviour (UB).
- Memory leaks.
- Use-after-free (UAF).
- Dangling pointers.
- Invalid memory operations.
- Other memory-related safety violations.

Compilation restrictions

Safetifier follows a strict design principle:

If a program contains a violation covered by its safety rules, the compiler must reject that program.

The goal is not simply to display warnings about potentially dangerous operations. The intended behavior is to prevent programs with confirmed violations from being compiled.

Internal architecture

Safetifier is designed around several cooperating subsystems:

- Memory State — tracks allocations and pointer states.
- Memory State Merger — combines memory states from different execution paths.
- CFG Analysis — represents program control flow.
- Data Flow Analysis — propagates memory information across basic blocks.
- UAF Analyzer — identifies invalid operations involving freed memory.
- Borrow Analysis — provides infrastructure for analyzing borrowing relationships.

Its memory model includes allocation states such as:

- "LIVE"
- "FREED"
- "MAYBE_FREED"
- "ESCAPED"
- "UNKNOWN"

Pointer states include:

- "NULLPTR"
- "VALID"
- "DANGLING"
- "UNKNOWN"

This allows the analysis to represent not only straightforward situations but also uncertainty introduced by different control-flow paths.

For example, if an allocation is still alive on one execution path but has been freed on another, the merged state can represent it as "MAYBE_FREED".

Long-term goal: Make memory safety verification an integral part of the compilation process.

---

2. Limits

Limits is a planned resource-control mechanism that allows developers to define restrictions on individual functions.

It is based on macros that specify how much of a particular resource a function is allowed to consume.

Supported units

TK-Language introduces several resource-limit units:

Unit| Meaning
"limitsb"| Limits expressed in bytes
"limitskb"| Limits expressed in kilobytes
"limitsmb"| Limits expressed in megabytes
"limits"| Automatic unit selection

The automatic "limits" mode is intended to select an appropriate unit based on the required resource measurement and configured limit.

For example, if a function uses 256 KB of stack space and its configured stack limit is 512 KB, the system can automatically work with "limitskb".

Available resource macros

Macro| Purpose
"#heap"| Restricts heap consumption
"#stack"| Restricts stack consumption
"#recursion"| Restricts recursion depth
"#thread"| Restricts thread usage

Syntax example

fn int add() {
    stat int a = 0;

    if(a < 500) {
        a++;
        add()
    }

    return a;
}

limits add() {
    #heap 0;
    #stack 256;
    #recursion 500;
}

In this example:

- Heap allocation is restricted to zero.
- Stack usage is restricted to 256 units.
- Recursion depth is restricted to 500.

The example illustrates the proposed syntax rather than a currently supported compiler feature.

Design goals

Limits is intended to:

- Make resource restrictions part of function declarations.
- Allow developers to define predictable resource budgets.
- Support different resource measurement units.
- Integrate with static analysis.
- Detect violations before program execution whenever they can be proven statically.

The larger goal is to make resource consumption a property that can be reasoned about during compilation.

---

3. Temp

Temp is a planned mechanism for controlling different phases of function compilation and execution through special macros.

Its purpose is to introduce explicit phase-oriented behavior into function definitions.

Available phase macros

Macro| Intended responsibility
"#init"| Function initialization phase
"#error_get"| Handling received compilation or other errors
"#end"| Final function execution phase

Syntax example

int add() {
    int x = 0;

    phase #init {
        x++;
    }

    phase #end {
        return x;
    }
}

In this example:

- "#init" represents the initialization stage.
- "#end" represents the final stage of function execution.

"#error_get" is intended to provide a mechanism for handling errors received during compilation or other relevant operations.

Design goals

Temp is intended to provide:

- Explicit control over function phases.
- A structured approach to initialization.
- A dedicated mechanism for error handling.
- A way to define behavior associated with the end of execution.

The exact interaction between compilation-time processing and runtime execution is part of the ongoing design.

---

4. ODS — Object Data Structures

ODS (Object Data Structures) is planned as one of the major architectural concepts of TK-Language.

Its purpose is to introduce an alternative to traditional Object-Oriented Programming (OOP).

ODS focuses on making the distribution of responsibilities between objects efficient, safe, and convenient.

Instead of simply reproducing conventional class-based organization, ODS introduces its own approach to defining objects and the data structures created from them.

Core concepts

"objs"

Defines an object from which data structures can be created.

"#One objs"

Defines an object that allows only one data structure to be created from its definition.

Objects can also receive parameters during their declaration.

These parameters may describe types and function signatures.

Syntax example

use tklib::ios;
use tklib::string;

objs terminal(string, fn void());

terminal shell(string input, fn void() run(string Input)) {
    fn void shell::run(string Input) {
        // code...
    }
}

#One objs user;

user MyUser {
    string password;
    string name;

    fn void UserUse(const string name, const string passwd) {
        // code...
    }
}

fn int main() {
    string inp;

    inputscan(inp);
    shell::run(inp);

    return 0;
}

Design goals

ODS is intended to provide:

- An alternative to traditional OOP.
- A different way of organizing data and behavior.
- Flexible object definitions.
- Parameterized object declarations.
- A mechanism for defining unique object structures through "#One objs".
- Efficient responsibility distribution between objects.

ODS is envisioned as a fundamental part of the future TK-Language ecosystem rather than a small syntactic addition.

---

Basic Syntax

TK-Language uses a C/C++-inspired syntax with its own language-specific constructs.

A simple illustrative example:

fn int add() {
    stat int a = 0;

    if(a < 500) {
        a++;
        add()
    }

    return a;
}

The example demonstrates several elements of the language's intended syntax:

- "fn" — function declaration.
- "int" — return and variable type.
- "stat" — variable declaration modifier.
- "if" — conditional statement.
- "return" — function return.

The language is still evolving, and its syntax and semantics may change during development.

---

Compiler Architecture

TK-Language follows a modular compiler architecture.

Its current architecture separates source processing, static analysis, and intermediate representation.

Compilation overview

             Source Files
                  |
                  v
              SourceLoader
                  |
                  v
                 Lexer
                  |
                  v
                 Parser
                  |
                  v
                  AST
                  |
                  v
           Semantic Analysis
                  |
                  v
             IR Infrastructure
                  |
                  v
              Safetifier
                  |
                  v
            Future Backend
                  |
                  v
             Native Binary

This diagram represents the intended compilation architecture. The complete integration of all stages is still under development.

Main compiler components

Directory| Responsibility
"compiler/tkc_frontend/"| Source processing and frontend
"compiler/tkc_static_analysis/semantic/"| Semantic analysis and type system
"compiler/tkc_static_analysis/safetifier/"| Static safety analysis
"compiler/tkc_ir_middleend/"| Intermediate representation
"tests/"| Compiler tests
"docs/"| Technical documentation

For a detailed explanation of the compiler architecture, internal components, and their relationships, see "ARCHITECTURE.md" (ARCHITECTURE.md).

---

Development Roadmap

TK-Language is being developed incrementally.

Its long-term roadmap includes:

- [x] Establish the initial compiler architecture.
- [x] Implement the Lexer.
- [x] Implement the Parser foundation.
- [x] Introduce the AST.
- [x] Implement initial semantic analysis.
- [x] Introduce the Type System.
- [x] Establish initial IR infrastructure.
- [x] Develop the Safetifier foundations.
- [ ] Expand compiler test coverage.
- [ ] Complete the static analysis infrastructure.
- [ ] Develop the full Safetifier system.
- [ ] Implement Limits.
- [ ] Develop Temp.
- [ ] Design and implement ODS.
- [ ] Complete AST-to-IR integration.
- [ ] Develop the backend for x86_64 and ARM64.
- [ ] Expand the standard library.
- [ ] Release the first stable compiler version.
- [ ] Begin bootstrapping.
- [ ] Progress toward self-hosting.

The roadmap is subject to change as the architecture and implementation evolve.

---

Building

TK-Language currently uses:

- C++20
- CMake 3.20+
- GCC/G++ or another compatible C++ compiler.

Clone the repository

git clone https://github.com/r4351546-source/TK-language.git
cd TK-language

Configure the project

cmake -S . -B build

Build the compiler

cmake --build build

Run tests

ctest --test-dir build --output-on-failure

The current CMake configuration includes a dedicated Lexer test target. Additional test coverage is being developed alongside the compiler components.

---

Issues and Contributions

TK-Language uses GitHub Issues to organize development, track bugs, document improvements, and coordinate future functionality.

Issues are an important part of the project's development workflow.

Types of issues

The repository uses labels to distinguish different kinds of work:

Label| Purpose
"bug"| Identifies incorrect or unexpected behavior
"enhancement"| Proposes new functionality or improvements
"good first issue"| Suitable tasks for new contributors
"accessibility"| Improvements to usability and accessibility
"tests"| Testing-related work

Issue structure

Development issues aim to provide clear and actionable descriptions.

Depending on the task, they may contain:

- Description — explains the problem or proposed change.
- Tasks — lists the required implementation steps.
- Expected Behavior — describes the intended result.
- Acceptance Criteria — defines when the issue can be considered complete.

This structure helps contributors understand not only what needs to be done, but also how to determine whether the implementation is correct.

Examples from the repository

- "#4 — Implement Safetifier" (https://github.com/r4351546-source/TK-language/issues/4)
- "#10 — Made UAF Analyzer for Safetifier" (https://github.com/r4351546-source/TK-language/issues/10)
- "#11 — Improve compiler error readability" (https://github.com/r4351546-source/TK-language/issues/11)
- "#12 — Remove duplicated worklist implementations" (https://github.com/r4351546-source/TK-language/issues/12)
- "#13 — Add SourceLoader tests" (https://github.com/r4351546-source/TK-language/issues/13)
- "#14 — Fix UAF analysis for STORE and CALL instructions" (https://github.com/r4351546-source/TK-language/issues/14)

These examples demonstrate the project's focus on compiler correctness, code quality, testing, and static analysis.

Contributing

Contributions are welcome.

Areas where contributions can be useful include:

- Compiler development.
- Lexer and Parser improvements.
- Semantic analysis.
- Safetifier development.
- IR infrastructure.
- Unit and integration tests.
- Documentation.
- Bug reports and architectural suggestions.

Before contributing, please read "CONTRIBUTING.md" (CONTRIBUTING.md).

You can explore open tasks in the "Issues section" (https://github.com/r4351546-source/TK-language/issues).

---

Repository Navigation

The repository contains several documents intended to make understanding and contributing to TK-Language easier.

File / Directory| Description
""ARCHITECTURE.md"" (ARCHITECTURE.md)| Detailed explanation of compiler architecture and internal components
""CONTRIBUTING.md"" (CONTRIBUTING.md)| Contribution guidelines and development workflow
""LICENSE"" (LICENSE)| Apache License 2.0
""eco.toml"" (eco.toml)| Project metadata and component information
"compiler/"| Compiler implementation
"tests/"| Unit tests
"docs/"| Technical documentation

Useful links:

- "GitHub Repository" (https://github.com/r4351546-source/TK-language)
- "Issues" (https://github.com/r4351546-source/TK-language/issues)
- "Pull Requests" (https://github.com/r4351546-source/TK-language/pulls)
- "TKI Foundation" (https://tkifoundation.vercel.app/)

---

The Language Speaks

A few imaginary answers from TK-Language itself.

Q: What are you trying to achieve?

«I want to give developers control over more than just the instructions their programs execute. I want them to control memory safety, resource consumption, and the structure of their software.»

Q: Why do you have Safetifier?

«Because detecting unsafe behavior should not be an optional afterthought. My goal is to make static safety verification a fundamental part of compilation.»

Q: Why create ODS instead of using traditional OOP?

«Because I don't want to simply repeat existing organizational models. I want to explore a different way of distributing responsibilities between objects and structuring data.»

Q: Are you trying to replace C++?

«I'm not here to imitate another language or become its replacement by declaration. I want to develop my own architecture, semantics, and ecosystem.»

Q: What is your ultimate goal?

«To become an independent programming language with its own compiler, standard library, compilation infrastructure, and eventually a se