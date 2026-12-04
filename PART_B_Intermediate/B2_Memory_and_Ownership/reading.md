# B2 Memory and Ownership

## Lesson 47: Qt Object Ownership vs. Smart Pointer Ownership

*(Continuing from [B1 — Lesson 44: Qt Properties & Object Introspection](../B1_QObject/reading.md#lesson-44-qt-properties--object-introspection--q_property-qmetaobject-qmetaproperty-and-runtime-inspection))*

### 1. The problem: Hundreds of objects need clear owners
Without clear ownership rules, dynamically allocated objects leak (no owner), double-delete (two competing owners), or become dangling pointers (used after another owner destroyed them).

### 2. Two ownership systems in Qt / C++
- **`QObject` parent-child ownership:** Parent `QObject` destroys all child `QObject`s when the parent is destroyed.
- **C++ RAII / smart pointers:** Exclusive or shared owners (`std::unique_ptr`, `QSharedPointer`) destroy their owned resource automatically when the owner's lifetime ends.

### 3. Qt parent-child ownership
```cpp
QWidget* parent = new QWidget();
QPushButton* button = new QPushButton("Click", parent);
delete parent; // Automatically destroys `button` too
```

### 4. Designing a `QObject` ownership tree (System Monitor)
- `MainWindow` owns `Dashboard`, `SystemMonitor`, and `SettingsDialog`.
- `Dashboard` owns `CPUWidget`, `MemoryWidget`, `DiskWidget`, and `NetworkWidget`.
- `SystemMonitor` owns its `QTimer` and `QObject`-based helpers.

### 5. Non-owning raw pointers (`T*`) are safe observers
`Dashboard* dashboard = new Dashboard(this);` stores a raw pointer `Dashboard*` only as an **observer/handle**—`MainWindow` owns `dashboard` through `QObject` parent-child ownership. Unclear/unmanaged ownership is dangerous, not the `T*` syntax itself.

### 6. Danger: Two competing owners for one `QObject`
```cpp
auto button = std::make_unique<QPushButton>("Click");
QWidget parent;
button->setParent(&parent); // Dangerous: competing owners!
```
If `parent` is destroyed first, Qt deletes `button`; then `unique_ptr`'s destructor runs and attempts a **double deletion**. Never attach two independent ownership systems to the same `QObject`.

### 7. Lifetime mechanisms compared

| Object form | Lifetime controlled by |
|---|---|
| Stack object (`QPushButton b;`) | Enclosing C++ scope |
| `std::unique_ptr<T>` | Exclusive smart-pointer owner |
| `QObject` child (`new T(parent)`) | Parent `QObject` |
| `QSharedPointer<T>` | Last remaining strong owner |

### 8. The stack-child destruction-order trap
Local stack objects destroy in **reverse construction order**:
- `QWidget parent; QPushButton button("Click", &parent);` → `button` destroys first (unregisters from `parent`), then `parent` destroys.
- `QPushButton button("Click"); QWidget parent; button.setParent(&parent);` → **`parent` destroys first** and tries to `delete` stack-allocated `button`!
**Safe practice:** Use heap-allocated children (`new QPushButton("Click", &parent)`) under `QObject` parents rather than stack-allocated children whose construction order could outlive or precede the parent's.

### 9. When `new` is idiomatic in Qt
`new QTimer(this)` is clean because `this` is an explicit owner. An unparented `new QTimer;` with no smart pointer or owner is a leak risk.

### 10. `QDialog` ownership & `Qt::WA_DeleteOnClose`
- Ownership ≠ visibility (`settingsDialog = new QDialog(this);` still needs `settingsDialog->show();`).
- If opening temporary dialogs repeatedly (`openSettings()`), either reuse a single dialog instance or set `dialog->setAttribute(Qt::WA_DeleteOnClose);` so closing frees it immediately instead of accumulating hidden dialogs until `MainWindow` closes.

### 11. `delete` vs. `deleteLater()`
Immediate `delete worker;` inside an active signal/event callback can crash if Qt is still dispatching events to `worker`. `worker->deleteLater();` posts a deferred deletion event processed safely when control returns to the event loop. *(Requires a running event loop; `worker` remains alive briefly until that event runs—use `QPointer<T>` if another pointer needs to detect destruction safely.)*

### 12. Combining Qt ownership and C++ smart pointers
- **`QObject` hierarchies** (widgets, timers, dialogs, controllers) → `QObject` parent-child ownership.
- **Independent non-`QObject` C++ classes** (e.g., `ReportGenerator`) → `std::unique_ptr<ReportGenerator>` (RAII).

### 13. Complete practical example
See [lesson47_ownership_tree/](examples/lesson47_ownership_tree/) demonstrating `MainWindow` → `QPushButton` + `SystemMonitor` → `QTimer`, plus `deleteLater()` triggered from `clicked`.

### 14. The 4-question ownership checklist
Whenever writing `new SomeClass(...)`, ask:
1. Who owns this object?
2. When will it be destroyed?
3. Can another object destroy it first?
4. Are multiple competing ownership systems involved?

### 15. Knowledge test
1. Who destroys `auto* button = new QPushButton("Submit", this);`?
2. Why is wrapping a parented `QObject` inside `std::unique_ptr` risky?
3. When is a stack-local `QPushButton` inside `create()` destroyed?
4. When is a raw pointer `T*` safe in Qt?
5. How should a `QTimer` whose lifetime matches `MainWindow` be owned?

### 16. Lesson recap
- `QObject` parent-child ownership manages GUI and `QObject` trees.
- `std::unique_ptr` manages exclusive ownership of independent C++ objects.
- `QPointer<T>` observes a `QObject` safely (nulls out when destroyed).
- Raw pointers are fine as non-owning handles when ownership is explicit and never duplicated across competing systems.

**Next up:** Lesson 48: Qt File Handling — `QFile`, `QIODevice`, `QTextStream`, and `QSaveFile` (continues in [B4 — Files, Settings & Encoding](../B4_Files_Settings_Encoding/reading.md)).

---

## Connect it
