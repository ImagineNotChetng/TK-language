# Expression analysis / Аналіз виразів

## English

### Recursive evaluation

`analyzeExpression(const Expr&)` recursively visits child expressions and returns a semantic `Type`. It uses `dynamic_cast` to select the AST case. A failed check reports a diagnostic and returns `INVALID`; parent expressions generally stop or propagate that invalid result. This is type analysis only: it does not evaluate runtime values.

Implementation: `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`; expression nodes: `compiler/tkc_frontend/ast/exprs.hxx`.

### Node behavior

| AST node | Recursive work and result |
|---|---|
| `LiteralExpr` | Maps integer, float, char, string, boolean, and `nullptr` tokens to their semantic types. Other token kinds are rejected. |
| `VariableExpr` | Looks up the name through nested scopes. Undefined names and function names used as values are rejected; otherwise returns the symbol's type. |
| `groupingExpr` | Requires a child and returns the child's analyzed type. |
| `newExpr` | Requires an initializer; resolves the allocated type; rejects invalid, plain `void`, and reference allocation types; analyzes and checks the initializer; returns pointer-to-allocated-type. |
| `delExpr` | Analyzes its operand. `delete nullptr` and deletion of a valid pointer return `void`; non-pointer operands are rejected. |
| `UnaryExpr` | Analyzes its operand, then checks the operator and operand type (see below). |
| `BinaryExpr` | Requires and analyzes both operands. If either is invalid, returns invalid; otherwise checks the operator and computes a result type. |
| `assignmentExpr` | Analyzes the target, unwraps grouping to check const/function assignment restrictions, analyzes the value, then checks simple or compound assignment. Returns the target type on success. |
| `callExpr` | Requires a variable identifier as callee; resolves a function symbol; analyzes each argument and checks count/types. Returns the declared function return type on success. |

### Operator rules

- Unary `+` and `-` accept numeric values and return their value type; `!` accepts `bool` and returns `bool`.
- Unary `&` requires an lvalue and returns a pointer to the operand's value type. Unary `*` requires a pointer with a pointee type and returns the pointee value type; dereferencing plain `void*` is rejected.
- `+`, `-`, `*`, `/` require numeric operands and return `float` if either operand is float, otherwise `int`.
- `==` and `!=` return `bool` for compatible types or two numeric operands. `<`, `>`, `<=`, `>=` require numeric operands and return `bool`.
- `&&` and `||` require boolean operands and return `bool`.
- `=` requires compatible target/value types. Compound `+=`, `-=`, `*=`, `/=` require numeric operands and a result compatible with the target type.

### Calls, references, and failures

For a call, the callee must be a direct variable name that resolves to a function. The analyzer checks argument count, visits every supplied argument (including extras), and checks types for arguments with corresponding parameters. Reference parameters additionally require an lvalue and compare the parameter's referred type with the argument's value type. If any call check fails, the call expression is invalid.

The helper `isLValue()` recognizes variable expressions, dereference expressions, and grouped lvalues. It is used by address-of, reference binding/arguments, and reference returns. Expressions with missing children, unsupported node kinds, unknown operators, or incompatible operand types report an error and return `INVALID`.

## Українською

### Рекурсивний аналіз

`analyzeExpression(const Expr&)` рекурсивно обходить дочірні вирази й повертає семантичний `Type`. Тип вузла AST визначається через `dynamic_cast`. Якщо перевірка не проходить, аналізатор виводить діагностику й повертає `INVALID`; батьківський вираз зазвичай зупиняє обчислення або передає цей некоректний результат далі. Це аналіз типів, а не виконання виразу.

Реалізація: `compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx`; вузли виразів: `compiler/tkc_frontend/ast/exprs.hxx`.

### Поведінка вузлів

| Вузол AST | Рекурсивна робота та результат |
|---|---|
| `LiteralExpr` | Перетворює токени int, float, char, string, boolean і `nullptr` на семантичні типи. Інші типи токенів відхиляються. |
| `VariableExpr` | Шукає ім'я у вкладених областях. Невідомі імена й використання функції як значення відхиляються; інакше повертається тип символу. |
| `groupingExpr` | Вимагає дочірній вираз і повертає тип після його аналізу. |
| `newExpr` | Вимагає ініціалізатор; розпізнає тип алокації; відхиляє некоректний тип, звичайний `void` і тип-посилання; аналізує та перевіряє ініціалізатор; повертає вказівник на тип алокації. |
| `delExpr` | Аналізує операнд. `delete nullptr` і звільнення коректного вказівника мають тип `void`; невказівникові операнди відхиляються. |
| `UnaryExpr` | Аналізує операнд, а потім перевіряє оператор і тип операнда (див. нижче). |
| `BinaryExpr` | Вимагає та аналізує обидва операнди. Якщо хоча б один некоректний, повертає `INVALID`; інакше перевіряє оператор і визначає тип результату. |
| `assignmentExpr` | Аналізує ціль, знімає дужки для перевірки присвоєння функції/const-змінній, аналізує значення та перевіряє звичайне чи складене присвоєння. У разі успіху повертає тип цілі. |
| `callExpr` | Вимагає ідентифікатор-змінну як викликану функцію; знаходить її символ; аналізує аргументи й перевіряє їхню кількість і типи. У разі успіху повертає оголошений тип результату. |

### Правила операторів

- Унарні `+` і `-` приймають числові значення й повертають їхній тип значення; `!` приймає `bool` і повертає `bool`.
- Унарний `&` вимагає lvalue й повертає вказівник на тип значення операнда. Унарний `*` вимагає вказівник із типом цілі та повертає тип значення цілі; розіменування звичайного `void*` заборонене.
- `+`, `-`, `*`, `/` вимагають числові операнди й повертають `float`, якщо хоча б один операнд float, інакше `int`.
- `==` і `!=` повертають `bool` для сумісних типів або двох числових операндів. `<`, `>`, `<=`, `>=` вимагають числові операнди та повертають `bool`.
- `&&` і `||` вимагають логічні операнди та повертають `bool`.
- `=` вимагає сумісності типів цілі й значення. Складені `+=`, `-=`, `*=`, `/=` вимагають числові операнди та сумісність результату з типом цілі.

### Виклики, посилання та помилки

Для виклику callee має бути безпосереднім ідентифікатором, що знаходиться в таблиці як функція. Аналізатор перевіряє кількість аргументів, обходить кожен переданий аргумент (зайві також) і перевіряє типи аргументів, для яких є відповідний параметр. Параметр-посилання додатково вимагає lvalue та порівнює тип посилання з типом значення аргументу. Якщо будь-яка перевірка виклику не пройшла, весь вираз виклику має некоректний тип.

Допоміжний `isLValue()` розпізнає змінні, вирази розіменування та lvalue у дужках. Він використовується для взяття адреси, прив'язування/передавання посилань і повернення посилань. Відсутні дочірні вузли, непідтримувані вузли, невідомі оператори або несумісні типи спричиняють помилку й результат `INVALID`.
