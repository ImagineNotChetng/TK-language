# Use-after-free analysis / Аналіз use-after-free

## English

The UAF component provides queries over a `MemoryState` and instruction-level classification results. Its public class is `analyzeUAF`, declared in `compiler/tkc_static_analysis/safetifier/analyses/uaf/uaf_methods.h`; result and diagnostic records are in `uafState.h`.

### Results and state interpretation

`UAFResult` includes `SAFE`, `USE_AFTER_FREE`, `DOUBLE_FREE`, `POSSIBLE_UAF`, and `UNKNOWN`. Pointer evaluation checks the pointer record, nullness, possible allocation targets, and each target's allocation state. A definite freed target without live/unknown alternatives is use-after-free; mixed or maybe-freed targets are possible UAF; absent or unresolved information is unknown.

Convenience queries include `checkDereference()`, `checkPointerUse()`, and `resolvePointer()`. The checks are conservative: they return false when the pointer is missing, may be null, has no known targets, or does not resolve to live allocation state. `resolvePointer()` returns an ID only when exactly one target is recorded.

### Instruction-facing interface

`analyzeInstruction()`, `analyzeFree()`, `analyzeCall()`, and `analyzeReturn()` expose instruction-level entry points. The API operates on IR instructions and memory-state IDs, not source AST names. `reportUAF()` writes a prefixed message to standard error and returns the message string.

### Integration status

The repository contains the UAF state and analysis implementation, while CFG/dataflow provides a separate propagation layer. Presence of these pieces does not establish a complete end-to-end safety guarantee: the modeled IR operations and transfer behavior remain limited, and the semantic analyzer does not invoke UAF analysis. See [`CFG documentation`](CFG/docs.md) and [`memory-state.md`](memory-state.md) for surrounding layers.

## Українською

Компонент UAF надає запити до `MemoryState` і класифікацію результатів на рівні інструкцій. Публічний клас — `analyzeUAF` у `compiler/tkc_static_analysis/safetifier/analyses/uaf/uaf_methods.h`; типи результатів і діагностик визначено в `uafState.h`.

### Результати та інтерпретація станів

`UAFResult` містить `SAFE`, `USE_AFTER_FREE`, `DOUBLE_FREE`, `POSSIBLE_UAF` і `UNKNOWN`. Перевірка вказівника враховує його запис, null-стан, можливі цільові алокації та стан кожної цілі. Однозначно звільнена ціль без живих чи невідомих альтернатив означає use-after-free; змішані або maybe-freed цілі дають можливий UAF; відсутні чи невизначені дані дають unknown.

Допоміжні запити: `checkDereference()`, `checkPointerUse()` і `resolvePointer()`. Вони консервативні: повертають false, якщо вказівник відсутній, може бути null, не має відомої цілі або не веде до живої алокації. `resolvePointer()` повертає ID лише за наявності рівно однієї записаної цілі.

### Інтерфейс для інструкцій

`analyzeInstruction()`, `analyzeFree()`, `analyzeCall()` і `analyzeReturn()` надають точки входу для аналізу IR-інструкцій. API працює з IR та ID стану пам'яті, а не з іменами AST. `reportUAF()` виводить повідомлення з префіксом у стандартний потік помилок і повертає рядок повідомлення.

### Статус інтеграції

У репозиторії є реалізація UAF-аналізу й станів, а CFG/dataflow надає окремий рівень поширення стану. Наявність цих компонентів не гарантує повну наскрізну перевірку: перелік IR-операцій і transfer-поведінка обмежені, а семантичний аналізатор не викликає UAF. Див. [документацію CFG](CFG/docs.ua.md) та [модель стану пам'яті](memory-state.md).
