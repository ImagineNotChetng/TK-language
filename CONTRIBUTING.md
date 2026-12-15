# Contributing to TK-Language

First of all, thank you for your interest in contributing to **TK-Language**!

TK-Language is an open-source programming language and toolchain project. Its development focuses on modular architecture, performance, memory safety, and low-level programming capabilities.

We welcome contributions of all kinds, including compiler improvements, bug fixes, language features, documentation, tests, and architectural suggestions.

This document describes how to contribute to the project.

---

## 1. Before You Start

Before making any changes, please:

- Read the project documentation.
- Familiarize yourself with the repository structure.
- Check existing issues and pull requests to avoid duplicated work.
- Make sure your proposed changes align with the project's goals and architecture.

If you plan to introduce a significant feature or architectural change, open an issue or discussion first.

This helps maintain consistency across the codebase and prevents unnecessary redesigns.

## 2. Types of Contributions

We welcome the following contributions:

- **Compiler:** Improvements to the compiler, including lexical analysis, parsing, AST, semantic analysis, and code generation.
- **Safetifier:** Improvements to static analysis, memory safety verification, borrow analysis, and control-flow analysis.
- **TK-Language:** New language features, syntax improvements, and language design proposals.
- **Standard Library:** Improvements and additions to TK-Language's standard library.
- **Testing:** Unit tests, integration tests, regression tests, and test infrastructure.
- **Documentation:** Technical documentation, examples, guides, and corrections.
- **Build System:** Improvements to CMake configuration and build infrastructure.
- **Bug Fixes:** Fixes for existing issues and unexpected behavior.

## 3. Development Workflow

The project uses Git and GitHub for version control and collaboration.

The recommended workflow is:

1. Fork the repository.
2. Clone your fork locally.
3. Create a dedicated branch for your contribution.
4. Implement your changes.
5. Build the project and run relevant tests.
6. Commit your changes.
7. Open a Pull Request against the appropriate upstream branch.

Avoid working directly on the main development branch.

### Branch Naming

Use descriptive branch names:

- `feature/feature-name` — new functionality.
- `fix/issue-description` — bug fixes.
- `refactor/component-name` — code restructuring.
- `docs/documentation-topic` — documentation changes.
- `test/test-description` — test-related changes.

## 4. Code Guidelines

All contributions should follow the existing coding conventions and architectural patterns.

### General Rules

- Write clear and maintainable code.
- Use descriptive names for classes, functions, variables, and types.
- Avoid unnecessary code duplication.
- Keep components focused on their responsibilities.
- Prefer explicit behavior over hidden side effects.
- Handle errors consistently.
- Avoid introducing unnecessary dependencies.
- Preserve compatibility with the existing build system.

### Architecture

TK-Language is designed around modular compiler architecture.

When modifying existing components:

- Respect the separation of responsibilities between modules.
- Avoid unnecessary coupling between unrelated components.
- Reuse existing abstractions where appropriate.
- Avoid introducing circular dependencies.
- Keep interfaces consistent with their intended responsibilities.

Architectural changes should have a clear justification.

Do not introduce large-scale structural changes without discussing them first.

## 5. Testing

Every contribution should be tested before submission.

Depending on the changes, this may include:

- Building the compiler.
- Running existing unit tests.
- Adding new tests for introduced functionality.
- Testing edge cases and invalid inputs.
- Checking that existing functionality has not regressed.

Bug fixes should ideally include a regression test demonstrating the corrected behavior.

A contribution that introduces new functionality without appropriate tests may require additional changes before merging.

## 6. Commit Guidelines

Write meaningful commit messages that describe what actually changed.

Examples:

- `[compiler] improve parser error handling`
- `[safetifier] add mutable borrow validation`
- `[tests] add semantic analysis test cases`
- `[docs] update language reference`

Avoid vague messages such as:

- `update`
- `fix`
- `changes`
- `stuff`

Keep commits reasonably focused and avoid combining unrelated changes.

## 7. Pull Requests

Before submitting a Pull Request, make sure that:

- Your changes have been tested.
- Your branch is up to date with the target branch.
- Your commits have meaningful messages.
- You have added or updated relevant tests.
- You have updated documentation when necessary.

### Pull Request Description

A good Pull Request should explain:

1. **What changed?** — A short description of the implementation.
2. **Why?** — The problem or motivation behind the change.
3. **How?** — Relevant implementation details.
4. **Testing** — What was tested and how.

Keep Pull Requests focused on a single logical change whenever possible.

All Pull Requests are subject to review. Changes may be requested before they are accepted.

## 8. Reporting Bugs

When reporting a bug, include:

- A clear description of the problem.
- Steps to reproduce it.
- Expected behavior.
- Actual behavior.
- Relevant error messages or logs.
- Build configuration and environment information, if relevant.

A minimal reproducible example is especially helpful.

## 9. Feature Proposals

New language features and significant compiler changes should be discussed before implementation.

A proposal should describe:

- The problem being addressed.
- The proposed solution.
- Possible alternatives.
- Compatibility implications.
- Potential impact on compiler architecture.

Language design decisions should prioritize consistency, predictability, and long-term maintainability.

## 10. Code of Conduct

All contributors are expected to behave respectfully and professionally.

- Respect other contributors and their work.
- Provide constructive feedback.
- Be open to technical discussion and alternative approaches.
- Focus discussions on technical matters rather than individuals.
- Avoid harassment, discrimination, and personal attacks.

Healthy technical disagreement is welcome. Disrespectful behavior is not.

## 11. Questions and Discussions

If you have questions about the project, its architecture, or a potential contribution, use the repository's GitHub Issues or Discussions.

For significant technical decisions, please provide enough context for others to understand your reasoning.

---

## Thank You!

Every contribution helps TK-Language evolve.

Whether you are fixing a small bug, improving compiler internals, writing tests, or proposing a major language feature, your work is appreciated.

**Thank you for helping build TK-Language!**