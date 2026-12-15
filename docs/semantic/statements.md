# Statement analysis / Аналіз інструкцій

## English

### Entry and dispatch

`analyzer::mainanalyzer()` walks `program.statements` in source order and calls `analyzeStatement()` for each non-null node. Null top-level or nested statements produce an error and make the result invalid; analysis continues where possible to report more issues. `analyzeStatement()` dispatches by AST node type using `dynamic_cast`. A recognized statement returns whether its semantic checks succeeded. An unrecognized statement reports an error.

Implementation: `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`; AST definitions: `compiler/tkc_frontend/ast/stmts.hxx`.

### Per-node traversal

| AST node | Traversal and checks |
|---|---|
| `varDeclStmt` | Delegates to `analyzeVariable()`. The declaration is entered into the current scope after its type, initializer, const/reference, and heap-allocation rules pass. |
| `fnstmt` | Delegates to `analyzeFunction()`. It resolves the signature, registers the function, creates a parameter scope, declares parameters, then analyzes body statements in order. It checks non-void return coverage before leaving the scope. |
| `Blockstmt` | Opens a scope, checks each child in order, records failures without stopping, then closes the scope. |
| `Ifstmt` | Requires a condition, analyzes it and requires `bool`; then analyzes each present branch. A missing branch is allowed. |
| `whileStmt` | Requires a condition of type `bool`, then analyzes the body if present. |
| `forStmt` | Opens a scope; analyzes optional initializer, condition, increment, then body; closes the scope. The condition must be `bool`; the increment must not have invalid type. |
| `expressionstmt` | Requires an expression, analyzes it, and succeeds unless its type is invalid. |
| `returnstmt` | Requires function context. A value-less return is valid only for `void`; a valued return is analyzed, checked against the function return type, and receives extra lvalue/lifetime checks for reference returns. |

### Function and return details

The function symbol is declared before its body, so direct recursion works. Since top-level statements are visited in order, calls to functions declared later are not resolved yet. Parameter types must resolve and cannot be plain `void`; duplicate parameter names are rejected. The function body shares the parameter scope unless it contains an explicit block, which adds another scope.

For a non-void function, `statementAlwaysReturns()` is a limited structural check: it recognizes a `return`, a block containing a recognized return, or an `if` with both branches recognized as returning. It does not prove loop termination or perform full control-flow analysis. The checker scans the function's top-level body for one such statement.

### Scope and recovery behavior

Blocks and `for` statements create scopes. `if` and `while` do not create a scope by themselves; a branch/body that is a block creates one through the block handler. A statement failure marks the enclosing block, function, or program invalid, while later siblings are still analyzed. The final `mainanalyzer()` result is false if any check failed or emitted a diagnostic.

## Українською

### Початок обходу та диспетчеризація

`analyzer::mainanalyzer()` обходить `program.statements` у вихідному порядку та викликає `analyzeStatement()` для кожного ненульового вузла. Нульова інструкція верхнього рівня чи всередині блока дає помилку й робить результат неуспішним; де можливо, аналіз триває, щоб знайти інші проблеми. `analyzeStatement()` визначає тип вузла AST через `dynamic_cast`. Розпізнана інструкція повертає результат своїх семантичних перевірок. Невідомий тип інструкції спричиняє помилку.

Реалізація: `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`; визначення AST: `compiler/tkc_frontend/ast/stmts.hxx`.

### Обхід вузлів

| Вузол AST | Обхід і перевірки |
|---|---|
| `varDeclStmt` | Передає роботу `analyzeVariable()`. Оголошення додається до поточної області після перевірок типу, ініціалізатора, const/reference та heap-алокації. |
| `fnstmt` | Передає роботу `analyzeFunction()`. Аналізатор розбирає сигнатуру, реєструє функцію, створює область параметрів, оголошує параметри й послідовно обходить тіло. Перед виходом з області перевіряє повернення для невvoid-функцій. |
| `Blockstmt` | Відкриває область видимості, послідовно перевіряє дочірні інструкції, накопичує помилки й закриває область. |
| `Ifstmt` | Вимагає умову, аналізує її та вимагає тип `bool`, після чого аналізує кожну наявну гілку. Відсутня гілка дозволена. |
| `whileStmt` | Вимагає умову типу `bool`, потім аналізує тіло, якщо воно є. |
| `forStmt` | Відкриває область; аналізує необов'язкові ініціалізатор, умову, крок і тіло; закриває область. Умова має бути `bool`, а крок не повинен мати некоректний тип. |
| `expressionstmt` | Вимагає наявність виразу, аналізує його та повертає успіх, якщо тип не є некоректним. |
| `returnstmt` | Вимагає контекст функції. `return` без значення дозволений лише для `void`; значення аналізується та звіряється з типом повернення. Для повернення-посилання додатково перевіряються lvalue і час життя. |

### Деталі функцій і повернення

Символ функції додається до таблиці перед аналізом її тіла, тому прямий рекурсивний виклик працює. Оскільки інструкції верхнього рівня обходяться за порядком, функція, оголошена пізніше, під час попереднього виклику ще не знайдена. Типи параметрів мають бути коректними; звичайний `void` як тип параметра заборонений. Повторні імена параметрів відхиляються. Тіло функції використовує ту саму область, що й параметри, якщо явний блок не створює вкладену область.

Для невvoid-функції `statementAlwaysReturns()` виконує обмежену структурну перевірку: розпізнає `return`, блок із розпізнаним поверненням або `if`, обидві гілки якого повертають. Вона не доводить завершення циклів і не виконує повного аналізу потоку керування. Перевірка шукає таку інструкцію серед інструкцій верхнього рівня тіла функції.

### Області видимості та продовження після помилок

Блоки й `for` створюють області видимості. Самі `if` і `while` область не створюють; якщо їхня гілка чи тіло є блоком, область відкриває обробник блока. Помилка інструкції робить неуспішним відповідний блок, функцію або програму, але аналіз наступних інструкцій триває. `mainanalyzer()` повертає `false`, якщо будь-яка перевірка не пройшла або було виведено діагностику.
