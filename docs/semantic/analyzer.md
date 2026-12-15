# Semantic analyzer / Семантичний аналізатор

## English

### Purpose and entry point

The semantic analyzer validates a parsed `program` AST. It checks names, declared types, expression compatibility, scopes, function calls and returns, and the required program entry point. It does not generate IR or perform the Safetifier's memory-flow analysis.

Public interface: `bool analyzer::mainanalyzer(const program& ast)`, declared in `compiler/tkc_static_analysis/semantic/analyzer/analyzer.hxx`. It resets its symbol table and per-run state, visits top-level statements, validates `main`, and returns `true` only if validation succeeded without reported errors. Diagnostics are written to standard error with the `Semantic error:` prefix.

### Components

- `analyzer/` traverses AST nodes and applies language rules.
- `Type/` represents primitive, pointer, reference, null-pointer, and invalid types; it provides compatibility checks and type formatting.
- `symbol/` stores a declaration's name, kind, type, constness, function parameter types, and scope/lifetime depths.
- `symboltable/` keeps nested scopes as a stack. Lookup searches from the innermost scope outward; declaration rejects a duplicate name in the current scope.

### Traversal and scope

Top-level declarations are analyzed in source order. A function is entered in the current scope before its body is checked, so it can call itself; a function declared later is not yet available for a call. Function parameters are declared in a function scope. Blocks and `for` statements create nested scopes. A declaration may shadow an outer declaration but may not duplicate a name in the same scope.

Supported statement checks include variable and function declarations, blocks, `if`, `while`, `for`, expression statements, and `return`. Conditions for `if`, `while`, and a present `for` condition must have boolean type. A non-void function is accepted only when the analyzer finds a return on all paths it recognizes: a return statement, a block containing a definitely returning statement, or an `if` with both branches definitely returning. Loops are not considered guaranteed to return.

### Types and expressions

`resolvetype()` maps AST base-type tokens for `int`, `float`, `char`, `bool`, and `void`, then applies pointer depth and an optional reference. Invalid references (including references to `void`, invalid, or another reference type) are rejected. Although the internal type model and literal analysis include `string`, the current AST type resolver does not resolve a source `string` type token.

The analyzer checks numeric arithmetic and comparisons, boolean logical operations, equality compatibility, assignments, unary operations, calls, and memory expressions. Numeric operations accept integer or float values; arithmetic yields float if either operand is float, otherwise int. Pointer and reference compatibility is structural, and `nullptr` is compatible with pointer types. A reference must bind to an lvalue; checks also reject a detected reference whose target does not live long enough. `new` validates its initializer and returns a pointer type; `delete` requires a pointer operand.

Functions are checked for valid return and parameter types, duplicate declarations/parameters, argument count and type, and return compatibility. `main` must be declared once at top level, return exactly `int`, and take no parameters.

### Current boundaries

This is an AST semantic checker, not a complete language specification. Its behavior is limited to AST node cases and rules implemented in `analyzer.cxx`; some language features and lifetime cases may be unsupported or approximated. In particular, the return-path check is deliberately simple and does not reason about loops or general control flow. Safetifier analyses are separate and are not invoked by `mainanalyzer()`.

### Source files

- `compiler/tkc_static_analysis/semantic/analyzer/analyzer.hxx`
- `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`
- `compiler/tkc_static_analysis/semantic/Type/`
- `compiler/tkc_static_analysis/semantic/symbol/`
- `compiler/tkc_static_analysis/semantic/symboltable/`
- AST input definitions: `compiler/tkc_frontend/ast/`

Detailed traversal notes: [`statements.md`](statements.md) and [`expressions.md`](expressions.md).

## Українською

### Призначення та точка входу

Семантичний аналізатор перевіряє AST типу `program`, створений парсером. Він перевіряє імена, оголошені типи, сумісність виразів, області видимості, виклики й повернення з функцій та обов'язкову точку входу. Він не генерує IR і не виконує аналіз потоків пам'яті Safetifier.

Публічний інтерфейс: `bool analyzer::mainanalyzer(const program& ast)` у `compiler/tkc_static_analysis/semantic/analyzer/analyzer.hxx`. Метод скидає таблицю символів і стан попереднього запуску, обходить інструкції верхнього рівня, перевіряє `main` і повертає `true`, лише якщо перевірка успішна та помилок не зареєстровано. Діагностика виводиться у стандартний потік помилок із префіксом `Semantic error:`.

### Компоненти

- `analyzer/` обходить вузли AST і застосовує правила мови.
- `Type/` представляє примітивні типи, вказівники, посилання, `nullptr` і некоректний тип; модуль надає перевірку сумісності та форматування типів.
- `symbol/` зберігає ім'я, категорію, тип, const-ознаку, типи параметрів функції та глибину області видимості/часу життя.
- `symboltable/` зберігає вкладені області видимості стеком. Пошук іде від внутрішньої області до зовнішньої; оголошення відхиляється, якщо ім'я вже є в поточній області.

### Обхід AST та області видимості

Оголошення верхнього рівня аналізуються в порядку появи у файлі. Функція реєструється перед перевіркою її тіла, тому може викликати саму себе; функція, оголошена пізніше, під час попереднього виклику ще недоступна. Параметри оголошуються в області функції. Блоки та інструкції `for` створюють вкладені області. Внутрішнє оголошення може затінити зовнішнє, але повторити ім'я в тій самій області не можна.

Перевіряються оголошення змінних і функцій, блоки, `if`, `while`, `for`, вирази та `return`. Умови `if`, `while` і наявна умова `for` мають бути логічного типу. Невoid-функція приймається, якщо аналізатор знаходить повернення на всіх шляхах, які він розпізнає: інструкцію `return`, блок із безумовно повертальною інструкцією або `if`, де обидві гілки гарантовано повертають. Цикли не вважаються гарантованим поверненням.

### Типи та вирази

`resolvetype()` зіставляє токени базових типів AST `int`, `float`, `char`, `bool` і `void`, потім застосовує глибину вказівника та необов'язкове посилання. Некоректні посилання (зокрема на `void`, некоректний тип або інше посилання) відхиляються. Хоча внутрішня модель і аналіз літералів містять `string`, поточний розпізнавач типів AST не перетворює токен вихідного типу `string`.

Аналізатор перевіряє числову арифметику й порівняння, логічні операції, сумісність рівності, присвоєння, унарні операції, виклики та вирази роботи з пам'яттю. Числові операції приймають цілі числа або float; арифметичний результат має тип float, якщо хоча б один операнд float, інакше int. Сумісність вказівників і посилань перевіряється структурно; `nullptr` сумісний із типом вказівника. Посилання має прив'язуватися до lvalue; також відхиляється виявлене посилання, ціль якого має коротший час життя. `new` перевіряє ініціалізатор і повертає тип-вказівник; `delete` вимагає операнд-вказівник.

Для функцій перевіряються типи повернення й параметрів, повторні оголошення та параметри, кількість і типи аргументів, сумісність значення `return`. Функція `main` має бути оголошена один раз на верхньому рівні, повертати саме `int` і не мати параметрів.

### Поточні межі

Це семантичний аналізатор AST, а не повна специфікація мови. Його поведінка обмежена типами вузлів та правилами, реалізованими в `analyzer.cxx`; деякі можливості мови та випадки часу життя можуть не підтримуватися або перевірятися наближено. Зокрема, перевірка шляхів повернення проста й не аналізує цикли чи загальний потік керування. Аналізи Safetifier відокремлені й не викликаються з `mainanalyzer()`.

### Файли реалізації

- `compiler/tkc_static_analysis/semantic/analyzer/analyzer.hxx`
- `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`
- `compiler/tkc_static_analysis/semantic/Type/`
- `compiler/tkc_static_analysis/semantic/symbol/`
- `compiler/tkc_static_analysis/semantic/symboltable/`
- Вхідні визначення AST: `compiler/tkc_frontend/ast/`

Докладно про обхід: [`statements.md`](statements.md) та [`expressions.md`](expressions.md).
