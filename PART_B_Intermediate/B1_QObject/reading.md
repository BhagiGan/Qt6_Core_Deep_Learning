# B1 QObject

## Lesson 33: Qt's Object Model — `QObject`, Parent-Child Ownership, and the Meta-Object System

*(Continuing from [C3 — Lesson 32: DLLs & Qt Plugins](../../PART_C_Advanced/C3_Libraries_and_Plugins/reading.md#lesson-32-dll-loading-symbol-exportimport-and-qt-plugins))*

### 1. The problem: Ordinary C++ objects lack Qt's event & lifetime infrastructure
In an event-driven desktop app with dozens of widgets, timers, and network/worker objects, manually deleting every heap object and wiring UI events with plain C++ calls does not scale. Qt builds an object system on top of C++ centered on **`QObject`**.

### 2. What is `QObject`?
`QObject` is the base class for Qt's event-driven and hierarchical types (`QWidget` → `QMainWindow` / `QPushButton`, `QTimer`, `QNetworkAccessManager`, etc.).

*(Value-like classes such as `QString` and `QList` do **not** inherit `QObject` because they don't need event loops, parent-child ownership trees, or meta-object introspection.)*

Key capabilities `QObject` provides:
- Parent-child object ownership
- Signals and slots
- `objectName()` and child lookup
- Runtime type & method introspection via the Meta-Object System
- Properties and event handling

### 3. Parent-child ownership
Passing a parent address (`&window`) transfers destruction responsibility to the parent `QObject`:

```cpp
int main() {
    QWidget window;
    QPushButton *button = new QPushButton("Click Me", &window);
    return 0;
} // `window` is destroyed -> Qt automatically destroys `button`
```

- Applies to `QObject`-derived objects (not arbitrary C++ objects like `std::string` or `std::vector`).
- If you manually `delete` a child early, Qt removes it from its parent's child list—never double-delete it or keep using a stale pointer.

### 4. What happens without a parent?
A dynamically allocated `QObject` with **no parent** (`new QPushButton("Click")`) is **not** automatically freed when its local pointer leaves scope—it leaks unless owned via `delete` or a compatible smart-pointer / ownership strategy.

### 5. Inspecting & changing parent-child links
- `object->parent()` returns `QObject*` (or `nullptr`).
- `parent.children()` returns `const QObjectList&`.
- `button->setParent(nullptr)` detaches ownership responsibility from that parent (it does *not* destroy the object).

### 6. `QObject` and `QWidget` inheritance
`QPushButton` → `QAbstractButton` → `QWidget` → `QObject`: widgets gain ownership, signals/slots, events, and meta-object features through inheritance.

### 7. Object names & `findChild()`
```cpp
QPushButton button("Submit");
button.setObjectName("submitButton");

QPushButton *found = window.findChild<QPushButton *>("submitButton");
```

`setObjectName()` + `findChild<T>()` lets you locate child objects in an object tree by name at runtime.

### 8. The Meta-Object System
Ordinary C++ lacks built-in runtime introspection of signals, slots, properties, and invokable methods. Qt adds this via:
- `QObject`
- `Q_OBJECT`
- `moc` (Meta-Object Compiler)
- `QMetaObject`

### 9. `Q_OBJECT`
Place `Q_OBJECT` inside any `QObject`-derived class that declares its own signals, slots, or Qt properties:

```cpp
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
};
```

Without `Q_OBJECT`, ordinary C++ inheritance still works, but the class gets no generated meta-object metadata of its own.

### 10. `moc` (Meta-Object Compiler)
Standard C++ compilers do not natively parse Qt's `signals:` / `slots:` / `Q_PROPERTY` declarations. During the build (`qt_standard_project_setup()` in CMake), `moc` scans headers containing `Q_OBJECT` and generates C++ meta-object implementation files that are compiled and linked automatically.

### 11. `QMetaObject`
Query runtime class metadata from any `QObject`:

```cpp
QPushButton button("Submit");
qDebug() << button.metaObject()->className();   // "QPushButton"
qDebug() << button.metaObject()->methodCount();
```

### 12. Complete example
See [lesson33_qobject_model/](examples/lesson33_qobject_model/):

```cpp
#include <QApplication>
#include <QDebug>
#include <QPushButton>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("QObject Example");
    window.resize(400, 200);

    QPushButton *button = new QPushButton("Click Me", &window);
    button->setObjectName("myButton");
    button->setGeometry(100, 70, 150, 40);

    qDebug() << "Button name:" << button->objectName();
    qDebug() << "Button class:" << button->metaObject()->className();

    window.show();
    return app.exec();
}
```

### 13. Practical exercises
Starter folder: [lesson33_qobject_practice/](exercises/lesson33_qobject_practice/)

- **Exercise A (Parent-child):** Create two child `QPushButton`s with `&window` as parent and inspect `window.children()`.
- **Exercise B (Object names):** Name them `"firstButton"` / `"secondButton"` and locate `"secondButton"` with `window.findChild<QPushButton *>("secondButton")`.
- **Exercise C (Destruction):** Connect a child `QObject`'s `QObject::destroyed` signal to a debug message, destroy the parent, and observe automatic child cleanup.

### 14. Lesson recap

| Concept | Why it exists |
|---|---|
| `QObject` | Foundation of Qt's object system |
| Parent-child ownership | Automatic destruction of child `QObject`s |
| `parent()` / `children()` | Inspect object-tree relationships |
| `objectName()` / `findChild()` | Name and search objects in a hierarchy |
| `Q_OBJECT` / `moc` | Macro + code generator enabling Qt's meta-object features |
| `QMetaObject` | Runtime class, method, signal/slot, and property metadata |

**Next up:** Lesson 34: Qt Signals and Slots — How Buttons Communicate with Your Code.

---

## Lesson 35: Qt Signals & Slots Internals — Direct vs. Queued Connections

### 1. The problem: When and where should a slot run?
When a signal fires (`connect(button, &QPushButton::clicked, this, &MainWindow::handleClick);`), does the slot run immediately inside the emitter, or get scheduled for later? What happens when a signal is emitted from a worker thread while the receiver lives on the GUI thread?

### 2. Two delivery models
- **Direct Connection:** Synchronous—the slot runs immediately on the emitting call stack before the emitter continues.
- **Queued Connection:** Deferred—Qt posts an invocation event to the receiver's event loop, and the emitter returns immediately.

### 3. `Qt::DirectConnection` — immediate execution
```cpp
QObject::connect(&worker, &Worker::workFinished,
                 &receiver, &Receiver::handleWorkFinished,
                 Qt::DirectConnection);
```
Calling `emit workFinished()` prints:
```text
1. Before signal
2. Slot executed
3. After signal
```
The emitter waits for the slot to finish before executing the line after `emit`.

### 4. `Qt::QueuedConnection` — deferred delivery
```cpp
QObject::connect(sender, &Sender::somethingHappened,
                 receiver, &Receiver::handleSomething,
                 Qt::QueuedConnection);
```
1. Signal is emitted.
2. Qt schedules a queued invocation in the receiver thread's event queue.
3. The receiver's **event loop** processes it and runs the slot later.

*(A running event loop in the receiver's thread is required for queued delivery.)*

### 5. `Qt::AutoConnection` (the default)
Omitting the fifth argument defaults to `Qt::AutoConnection`. At **emission time**, Qt compares the **emitting thread** with the **receiver's thread affinity**:
- **Same thread** → behaves like `Qt::DirectConnection` (immediate).
- **Different thread** → behaves like `Qt::QueuedConnection` (scheduled onto the receiver's thread).

### 6. Why GUI apps need queued connections
Running a 5-second `calculateSystemInformation()` on the main GUI thread blocks `app.exec()` so the window freezes and stops repainting. Instead, compute on a worker thread and emit a result signal across threads to the GUI thread:

```text
MAIN GUI THREAD (MainWindow)
   │ request background work
   ▼
WORKER THREAD (collect CPU/RAM/disk metrics)
   │ emit result signal (QueuedConnection across threads)
   ▼
GUI thread event loop updates QLabel / graphs safely
```

### 7. Thread affinity (`thread()` & `QThread::currentThread()`)
Every `QObject` belongs to the thread where it was created (its **thread affinity**). Widgets belong to the main GUI thread and must **not** be mutated directly from worker threads—emit signals from workers so queued delivery runs the UI update on the GUI thread.

### 8. Direct vs. queued comparison & critical warning

| Feature | `Qt::DirectConnection` | `Qt::QueuedConnection` |
|---|---|---|
| Execution timing | Immediate (synchronous) | Deferred (scheduled) |
| Thread where slot runs | Thread emitting the signal | Receiver's home thread |
| Emitter waits for slot? | Yes | No (continues after queueing) |
| Requires receiver event loop? | No | Yes |
| Common use | Same-thread immediate calls | Cross-thread / deferred delivery |

**Critical warning:** `QueuedConnection` means **deferred delivery**, *not* "run in a background thread." If `receiver` lives in the GUI thread, a queued slot still executes in the GUI thread when its event loop runs.

### 9. Choosing connection types explicitly
Pass `Qt::DirectConnection`, `Qt::QueuedConnection`, or omit for `Qt::AutoConnection` (preferred default unless you have a specific reason).

### 10. Connection lifetime & lambda context objects
- When a `QObject` sender or receiver is destroyed, Qt automatically disconnects its `QObject`-based connections.
- **Lambda rule:** Always pass a `QObject` **context object** (e.g. `this` or `&window`) when a lambda captures objects whose lifetime matters:
  ```cpp
  connect(button, &QPushButton::clicked, this, [this]() {
      updateSomething();
  });
  ```
  When `this` is destroyed, Qt automatically breaks the connection.

### 11. Practical example
See [lesson35_signals_connections/](examples/lesson35_signals_connections/):

```cpp
#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Signals and Slots");

    auto *layout = new QVBoxLayout(&window);
    auto *label = new QLabel("Waiting...");
    auto *button = new QPushButton("Click Me");

    layout->addWidget(label);
    layout->addWidget(button);

    QObject::connect(button, &QPushButton::clicked, &window, [label]() {
        qDebug() << "Slot executed";
        label->setText("Button clicked!");
    });

    window.show();
    return app.exec();
}
```

### 12. The event loop's role (`app.exec()`)
`app.exec()` drives mouse/keyboard events, repaints, timers, and **queued signal deliveries**. Without a running event loop, queued invocations sit unprocessed.

### 13. Signals & slots vs. ordinary function calls & System Monitor design
An ordinary call (`calculateCPU()`) tightly couples caller to callee. Emitting `emit cpuUsageUpdated(45.7)` broadcasts an event to zero or many listeners (`MainWindow` label, `CpuGraph`, `Logger`, alerts) without the emitter knowing who is listening.

### 14. Practice exercises
Starter folder: [lesson35_connections_practice/](exercises/lesson35_connections_practice/)

1. **Immediate response:** Connect a signal to a slot/lambda with `Qt::DirectConnection`, print `"Before signal"`, `"Slot running"`, `"After signal"`, and predict the order first.
2. **Deferred response:** Switch the connection to `Qt::QueuedConnection` (with a running event loop) and compare the output order.
3. **Multiple receivers:** Connect one signal to two separate receiver functions/lambdas and verify both run.
4. **Inspect threads:** Log `QThread::currentThread()` inside both the emitter and the receiver slot.

### 15. Lesson recap
- **Signal:** announces an event occurred.
- **Slot:** responds to a signal.
- **`Qt::DirectConnection`:** synchronous call on the emitting thread.
- **`Qt::QueuedConnection`:** scheduled on the receiver's event loop in the receiver's thread.
- **`Qt::AutoConnection`:** picks direct (same thread) or queued (different thread) at emission time.

**Next up:** Lesson 36: `Q_OBJECT`, `moc`, `QMetaObject`, `Q_PROPERTY`, and `Q_INVOKABLE` — how Qt makes C++ objects discoverable at runtime.

---

## Lesson 36: Qt's Meta-Object System — `Q_OBJECT`, `moc`, `Q_PROPERTY`, and `Q_INVOKABLE`

### 1. The problem: Ordinary C++ lacks runtime reflection
With a plain C++ class (`class Person { public: void sayHello(); };`), the compiler knows its name and methods, but the running program cannot ask by string at runtime: *"What is this object's class name? Does it have an `age` property? Can I invoke a method by name?"* GUI builders, property editors, serialization, plugins, and QML bindings need this runtime metadata.

### 2. What is Qt's Meta-Object System?
Qt extends participating `QObject` subclasses with runtime metadata on top of C++:

| Capability | What it allows |
|---|---|
| Runtime class info | Query class name and hierarchy via `metaObject()` |
| Signals and slots | Loosely coupled event communication |
| Properties | Read/write encapsulated properties by name (`property()` / `setProperty()`) |
| Invokable methods | Call marked methods dynamically via `QMetaObject::invokeMethod()` |
| Introspection & dynamic properties | Inspect methods/signals/properties and attach runtime properties |

### 3. `Q_OBJECT`
Placing `Q_OBJECT` inside a `QObject`-derived class tells Qt's build tools to generate meta-object metadata for that class. Without `Q_OBJECT`, parent-child ownership still works, but the class cannot properly declare its own signals, slots, or `Q_PROPERTY` metadata.

### 4. `moc` (Meta-Object Compiler) & build integration
When you declare `signals: void valueChanged(int);`, you do **not** write its C++ function body. During CMake builds (`qt_standard_project_setup()`):
1. CMake detects `Q_OBJECT` headers and invokes `moc`.
2. `moc` generates C++ source implementing the class's `QMetaObject` data and signal dispatch machinery (`moc` generates C++; it does *not* replace the C++ compiler).
3. Your normal compiler compiles both your `.cpp` files and the `moc`-generated C++ files, and the linker combines them.

*(Linker errors mentioning missing `vtable` / `metaObject` symbols usually mean `moc` didn't process the `Q_OBJECT` class.)*

### 5. `QMetaObject`
Query runtime metadata from any `QObject`:

```cpp
Device device;
qDebug() << device.metaObject()->className(); // "Device"
```

### 6. `Q_PROPERTY` — exposing encapsulated state
Syntax:
```cpp
Q_PROPERTY(Type name READ getter WRITE setter NOTIFY signal)
```

| Keyword | Meaning |
|---|---|
| `READ` | Getter function used to read the property |
| `WRITE` | Setter function used to modify the property |
| `NOTIFY` | Signal emitted when the property value changes |

### 7. Implementing a property (`Device`)
See [lesson36_meta_object/](examples/lesson36_meta_object/):

```cpp
class Device : public QObject {
    Q_OBJECT
    Q_PROPERTY(double temperature READ temperature WRITE setTemperature NOTIFY temperatureChanged)

public:
    explicit Device(QObject *parent = nullptr);
    double temperature() const;
    void setTemperature(double value);
    Q_INVOKABLE void resetDevice();

signals:
    void temperatureChanged(double value);

private:
    double m_temperature = 25.0;
};
```

In `setTemperature(double value)`:
```cpp
void Device::setTemperature(double value) {
    if (m_temperature == value)
        return; // avoid redundant notifications
    m_temperature = value;
    emit temperatureChanged(m_temperature);
}
```
*(Note: For computed floating-point values, exact `==` may not be appropriate; here it guards direct assignment.)*

### 8. Reading & writing properties via Qt (`property` / `setProperty`)
- `device.property("temperature").toDouble()` reads via the `READ` getter, returning a `QVariant`.
- `device.setProperty("temperature", 75.0)` writes via the `WRITE` setter—so validation, guards, and `emit temperatureChanged(...)` still run!
- **Important:** `NOTIFY` only *declares* which signal corresponds to changes; your setter must explicitly `emit` it.

### 9. `Q_INVOKABLE` — runtime method invocation
Mark a method `Q_INVOKABLE` (or make it a slot) so Qt exposes it in meta-object method metadata for runtime invocation via `QMetaObject::invokeMethod()`:

```cpp
Q_INVOKABLE void resetDevice();

// Later:
QMetaObject::invokeMethod(&device, "resetDevice");
```

`Q_INVOKABLE` still follows normal C++ access control (`public`/`protected`/`private`) and can still be called directly as an ordinary C++ method.

### 10. Real-world Qt uses
Qt's meta-object system powers signals/slots, Qt Designer UI connections, `Q_PROPERTY` bindings & QML integration, Qt plugin discovery, property editors, and runtime invocation.

### 11. Five common mistakes to avoid
1. Thinking `Q_OBJECT` is an ordinary function rather than a macro driving `moc`.
2. Thinking `moc` replaces the C++ compiler (it generates C++ code for the compiler).
3. Thinking `Q_PROPERTY` creates the underlying member variable for you.
4. Thinking `NOTIFY` automatically emits the change signal without `emit` in your setter.
5. Thinking `Q_INVOKABLE` replaces normal C++ calls or bypasses C++ access specifiers.

### 12. Practice exercises
Starter folder: [lesson36_meta_object_practice/](exercises/lesson36_meta_object_practice/)

1. **Runtime class name:** Create a `QObject` subclass `Computer` and print `metaObject()->className()`.
2. **Read-only property:** Add `Q_PROPERTY(int ram READ ram)` and read `computer.property("ram")`.
3. **Writable property:** Add `WRITE setRam` and modify it via `computer.setProperty("ram", 16)`.
4. **Notification signal:** Add `NOTIFY ramChanged` + `signals: void ramChanged(int);`, connect a lambda, and `emit` on change.
5. **Invokable method:** Add `Q_INVOKABLE void restart()` printing `"Computer restarting..."` and call it via `QMetaObject::invokeMethod()`.

### 13. Lesson recap
- `Q_OBJECT` enables meta-object features; `moc` generates the supporting C++ code; `QMetaObject` exposes runtime metadata.
- `Q_PROPERTY` exposes encapsulated state (`READ`/`WRITE`/`NOTIFY`) to Qt's property system.
- `Q_INVOKABLE` exposes methods to runtime invocation via `QMetaObject::invokeMethod()`.

**Next up:** Lesson 37: Qt Properties Deep Dive — `READ`, `WRITE`, `NOTIFY`, `MEMBER`, `CONSTANT`, `FINAL`, `BINDABLE`, and Dynamic Properties.

---

## Lesson 37: Qt Properties Deep Dive — `READ`, `WRITE`, `NOTIFY`, `MEMBER`, `CONSTANT`, `FINAL` & Dynamic Properties

### 1. The problem: Keeping UI and consumers synchronized with changing data
Manually updating every widget, graph, logger, and alert whenever `cpuUsage` changes creates tight coupling. **Qt properties + `NOTIFY` signals** turn raw fields into a structured contract so consumers observe changes cleanly.

### 2. What is a Qt property?
`Q_PROPERTY` declares meta-object metadata describing how Qt systems can read, write, and observe a property:

```cpp
Q_PROPERTY(double cpuUsage READ cpuUsage WRITE setCpuUsage NOTIFY cpuUsageChanged)
```

### 3. `READ` — controlled read access
`READ cpuUsage` points Qt at your `const` getter (`double cpuUsage() const`), protecting internal state (`m_cpuUsage`) from unvalidated direct writes.

### 4. `WRITE` — controlled modification
`WRITE setCpuUsage` routes property writes through your setter, where you can enforce invariants (such as `0.0 <= value && value <= 100.0`), skip redundant updates, log changes, and emit signals.

### 5. `NOTIFY` — broadcasting changes
```cpp
void CpuMonitor::setCpuUsage(double value) {
    if (m_cpuUsage == value)
        return;
    m_cpuUsage = value;
    emit cpuUsageChanged(m_cpuUsage);
}
```
Consumers connect to `cpuUsageChanged` without `CpuMonitor` knowing who is listening.

### 6. `CONSTANT` — fixed for the object's lifetime
Use `CONSTANT` (no `WRITE`, no `NOTIFY`) when a property's value never changes after object construction (device model name, immutable version string):

```cpp
Q_PROPERTY(QString modelName READ modelName CONSTANT)
```

### 7. `MEMBER` — direct member association
```cpp
Q_PROPERTY(int batteryLevel MEMBER m_batteryLevel NOTIFY batteryLevelChanged)
```
Associates the property directly with `m_batteryLevel` without writing a boilerplate getter/setter.
- **Trade-off:** Less control for validation; and mutating `m_batteryLevel` directly in C++ does **not** automatically emit `batteryLevelChanged`—use `READ`/`WRITE`/`NOTIFY` whenever validation or strict emission guarantees matter.

### 8. `FINAL` — preventing property overrides
```cpp
Q_PROPERTY(QString deviceName READ deviceName FINAL)
```
Indicates in Qt's property metadata that derived classes should not redefine/override this property. *(Distinct from C++'s `final` keyword on classes/virtual methods.)*

### 9. Dynamic properties (runtime metadata)
Attach ad-hoc properties to any `QObject` at runtime without declaring `Q_PROPERTY`:

```cpp
device.setProperty("temperature", 65.5);
button->setProperty("importance", "high"); // e.g. matched in QSS: QPushButton[importance="high"]
```

Useful for plugin metadata, widget styling tags, and debugging—not a substitute for strongly typed `Q_PROPERTY` declarations on core class state.

### 10. `BINDABLE` — reactive property bindings (Qt 6)
Qt 6 adds reactive property bindings (`QProperty`, `QBindable`, `BINDABLE`) where dependent properties (like `temperatureStatus` derived from `temperature`) recalculate automatically instead of manually wiring every change slot. *(Covered in depth in a dedicated bindings lesson.)*

### 11. Property keyword comparison

| Keyword | Purpose | Typical use |
|---|---|---|
| `READ` | Getter used to read value | Every readable property |
| `WRITE` | Setter used to modify value | Writable properties with validation/signals |
| `NOTIFY` | Signal emitted when value changes | UI / observer synchronization |
| `MEMBER` | Binds directly to a member variable | Simple boilerplate-free properties |
| `CONSTANT` | Value never changes after construction | Fixed identifiers / model names |
| `FINAL` | Not intended to be overridden in subclasses | Base-class design guarantees |
| `BINDABLE` | Exposes Qt 6 `QBindable` support | Reactive property bindings |

### 12. System Monitor design: Read-only vs. writable properties
Not every property should have `WRITE`:
- Measured `CpuMonitor::usage` (`READ usage NOTIFY usageChanged`) is **read-only** to external consumers (only OS sampling updates `m_usage`).
- Application version / serial number → `CONSTANT` or read-only.
- Window title / selected theme → writable (`READ`/`WRITE`/`NOTIFY`).

### 13. Practical experiment — runtime `QMetaProperty` introspection
See [lesson37_properties_introspection/](examples/lesson37_properties_introspection/):

```cpp
const QMetaObject *meta = device.metaObject();
for (int i = meta->propertyOffset(); i < meta->propertyCount(); ++i) {
    QMetaProperty property = meta->property(i);
    qDebug() << "Property:" << property.name()
             << "Type:" << property.typeName()
             << "Value:" << property.read(&device);
}
```

### 14. Practice exercises
Starter folder: [lesson37_properties_practice/](exercises/lesson37_properties_practice/)

- **Exercise A (Read-only):** Add `serialNumber` (`READ` only, no `WRITE`, no `NOTIFY`).
- **Exercise B (Writable + validated):** Add `brightness` (`READ`/`WRITE`/`NOTIFY`, clamped/validated `0..100`, no duplicate emit when unchanged).
- **Exercise C (Dynamic property):** Attach `device.setProperty("connected", true);` at runtime and read it back.
- **Exercise D (Design decision):** Choose read-only, writable, `CONSTANT`, or dynamic for: Application version, CPU usage, User-selected theme, and Device model.

### 15. Lesson recap
A Qt property is a controlled meta-object contract over private data (`READ` to inspect, `WRITE` to validate/mutate, `NOTIFY` to broadcast, `CONSTANT`/`FINAL` for invariants, `MEMBER`/`BINDABLE` for concise/reactive properties, and dynamic properties for runtime metadata).

**Next up:** Lesson 38: `QVariant` & `QMetaType` — storing, transporting, and inspecting values of unknown or dynamic types (connects to [A6 — Basic Qt Classes](../../PART_A_Beginners/A6_Basic_Qt_Classes/reading.md)).

---

## Lesson 42: Qt Events Deep Dive — `QEvent`, Mouse/Keyboard Events, Event Filters, and Custom Events

*(Continuing from [A6 — Lesson 41: `QTimer` and Qt Event Processing](../../PART_A_Beginners/A6_Basic_Qt_Classes/reading.md#lesson-41-qtimer-and-qt-event-processing--building-live-updating-applications))*

### 1. The problem: Reacting to user and system input
Clicking panels, pressing `Ctrl+S` or `Escape`, resizing, closing, and hovering all require Qt to route input and system notifications to the right target objects via **events**.

### 2. What is an event?
An **event** is an object representing something that happened (`QMouseEvent`, `QKeyEvent`, `QResizeEvent`, `QCloseEvent`, `QPaintEvent`), created from OS input or internal Qt postings and delivered to a target `QObject` / `QWidget`.

### 3. Events vs. signals and slots

| Events | Signals and slots |
|---|---|
| Represent something that happened to an object | Communication mechanism between objects |
| Delivered to a specific target object | Connect sender signals to any number of slots |
| Handled by overriding `mousePressEvent()`, `event()`, etc. | Handled via `connect()` (`QPushButton::clicked`) |

Use high-level signals/slots (`clicked()`) for ordinary button clicks; override low-level event handlers only when you need fine-grained input or widget behavior control.

### 4. `QEvent` and `QObject::event()`
`QEvent` is the base class for all event objects (`QMouseEvent`, `QKeyEvent`, `QResizeEvent`, ...). Inspect `event->type()` (e.g., `QEvent::MouseButtonPress`) in `bool event(QEvent *event)`, or override specialized widget handlers.

### 5. Mouse events & coordinate systems
Specialized handlers: `mousePressEvent()`, `mouseReleaseEvent()`, `mouseMoveEvent()`, `mouseDoubleClickEvent()`.

In Qt 6:
- `event->position()` → `QPointF` in **local widget coordinates**
- `event->globalPosition()` → `QPointF` in **screen coordinates**

Call `QWidget::mousePressEvent(event);` if you want default base-class handling to continue as well.

### 6. Keyboard events (`keyPressEvent` / `keyReleaseEvent`)
Keyboard events go to the widget that currently holds **keyboard focus**—call `setFocusPolicy(Qt::StrongFocus)` (or `setFocus()`) on custom widgets that need key input:

```cpp
if (event->key() == Qt::Key_S && event->modifiers() == Qt::ControlModifier) {
    qDebug() << "Ctrl + S pressed";
}
```

*(For app-wide shortcuts, prefer `QShortcut` or `QAction` shortcuts over manual `keyPressEvent` checks.)*

### 7. Resize, close, and paint events
- `resizeEvent(QResizeEvent *event)` — inspect `event->size()` and `event->oldSize()`.
- `closeEvent(QCloseEvent *event)` — call `event->accept()` to allow closing, or `event->ignore()` to veto closing (e.g., unsaved changes / running work).
- `paintEvent(QPaintEvent *event)` — called when the widget needs repainting (`QPainter`).

### 8. Accepting and ignoring events
`event->accept()` marks an event handled; `event->ignore()` marks it unhandled (which, for certain event types like key events, lets it propagate to a parent widget).

### 9. Event filters (`eventFilter()` + `installEventFilter()`)
Instead of subclassing 20 different widgets to watch their clicks, install a `QObject` **event filter**:
- Return `false` → observe the event and let normal delivery continue.
- Return `true` → **consume** the event so the watched target never processes it.

```cpp
bool ClickMonitor::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress) {
        qDebug() << "Mouse pressed on:" << watched->objectName();
    }
    return false;
}
```

Pass a parent (e.g., `new ClickMonitor(this)`) so parent-child ownership cleans up the filter cleanly.

### 10. Custom events (`QEvent::registerEventType()` + `postEvent()`)
```cpp
class DataReadyEvent : public QEvent {
public:
    static QEvent::Type eventType() {
        static const auto type = static_cast<QEvent::Type>(QEvent::registerEventType());
        return type;
    }
    DataReadyEvent() : QEvent(eventType()) {}
};

QCoreApplication::postEvent(targetObject, new DataReadyEvent());
```
Qt takes ownership of events passed to `postEvent()` and deletes them after delivery.

### 11. System Monitor mapping & example
See [lesson42_events_and_filters/](examples/lesson42_events_and_filters/) for a buildable `ClickableWidget` + `ClickMonitor` demo.

| Requirement | Qt mechanism |
|---|---|
| Click on custom CPU panel | `mousePressEvent()` |
| Press `Escape` | `keyPressEvent()` |
| Window resize / close veto | `resizeEvent()` / `closeEvent()` |
| Monitor clicks across many widgets | `eventFilter()` |
| `Ctrl + S` shortcut | `QShortcut` / `QAction` |
| Standard button click | `QPushButton::clicked` signal |

### 12. Knowledge check
1. Which function handles a mouse button press in a custom `QWidget`?
2. What does returning `true` from `eventFilter()` do?
3. Which object normally receives a keyboard event?
4. Which mechanism is usually best for responding to a `QPushButton` click?

### 13. Lesson recap
- **Signals & slots:** object-to-object event communication.
- **Events:** notifications delivered to a target object (`QEvent` subclasses).
- **Event filters:** inspect or intercept events before the watched object processes them.

**Next up:** Lesson 43: Qt Logging and Debugging (`qDebug`, `qInfo`, `qWarning`, `qCritical`, `qFatal`, and message handlers — connects to [B4 — Files, Settings & Logging](../B4_Files_Settings_Encoding/reading.md)).

---

## Lesson 44: Qt Properties & Object Introspection — `Q_PROPERTY`, `QMetaObject`, `QMetaProperty`, and Runtime Inspection

*(Continuing from [B4 — Lesson 43: Qt Logging & Debugging](../B4_Files_Settings_Encoding/reading.md#lesson-43-qt-logging-and-debugging--qdebug-qinfo-qwarning-qcritical-qfatal-and-logging-categories))*

### 1. The problem: Plain C++ members are invisible at runtime
A plain struct/class (`double cpuUsage = 45.6;`) gives Qt no runtime metadata—generic property editors, QML bindings, or settings panels cannot ask what properties exist, read/write them by string name, or observe changes automatically.

### 2. What is a Qt property?
`Q_PROPERTY` registers a named attribute and its access contract (`READ`, `WRITE`, `NOTIFY`) in Qt's meta-object system—it does **not** create a member variable for you; your class keeps its private field (e.g., `m_cpuUsage`) encapsulated.

### 3. Building `CpuMonitor` with `Q_PROPERTY`
```cpp
class CpuMonitor : public QObject {
    Q_OBJECT
    Q_PROPERTY(double cpuUsage READ cpuUsage NOTIFY cpuUsageChanged)
    Q_PROPERTY(int updateInterval READ updateInterval WRITE setUpdateInterval)

public:
    explicit CpuMonitor(QObject *parent = nullptr);
    double cpuUsage() const;
    void setCpuUsage(double usage);
    int updateInterval() const;
    void setUpdateInterval(int interval); // e.g., reject interval < 100

signals:
    void cpuUsageChanged();

private:
    double m_cpuUsage = 0.0;
    int m_updateInterval = 1000;
};
```

In `setCpuUsage`, guard with `if (m_cpuUsage == usage) return;` before emitting `cpuUsageChanged()` so unchanged updates don't spam the GUI.

### 4. Connecting `NOTIFY` to the UI
```cpp
connect(&cpuMonitor, &CpuMonitor::cpuUsageChanged,
        this, &MainWindow::updateCpuLabel);
```
The UI reacts when `cpuUsageChanged()` fires instead of polling.

### 5. `QMetaObject` & runtime introspection
Query `cpuMonitor.metaObject()` (`<QMetaObject>`, `<QMetaProperty>`) to inspect `className()`, `propertyCount()`, and iterate `metaObject->property(i)` (note that `propertyCount()` includes inherited properties such as `QObject::objectName`).

### 6. Dynamic access (`property()` / `setProperty()`) vs. dynamic properties
- `cpuMonitor.property("cpuUsage")` / `cpuMonitor.setProperty("updateInterval", 2000)` route through the declared `Q_PROPERTY` metadata (`READ`/`WRITE` accessors).
- Calling `widget->setProperty("severity", "high")` for an **undeclared** name attaches a **dynamic property** at runtime (useful for QSS selectors like `QLabel[severity="high"] { color: red; }`, though stylesheets may need repolishing after changes). Dynamic properties are *not* added to the class's `QMetaObject` list.

### 7. `QMetaProperty` inspection & invocation
Look up a single property with `metaObject->indexOfProperty("cpuUsage")` and inspect `isReadable()`, `isWritable()`, `hasNotifySignal()`, or call `property.read(&cpuMonitor)` / `property.write(&cpuMonitor, 2000)`. This lets a generic settings UI inspect an unknown `QObject` and auto-generate controls (spin box for `int`, checkbox for `bool`, read-only label when `!isWritable()`).

### 8. `Q_INVOKABLE` reminder
Marking a method `Q_INVOKABLE` exposes it to `QMetaObject::invokeMethod(&cpuMonitor, "startMonitoring");`—it does *not* automatically make the method thread-safe or asynchronous across threads.

### 9. Complete mini-project — Generic Qt property inspector
See [lesson44_property_inspector/](examples/lesson44_property_inspector/) (`main.cpp` + `CMakeLists.txt` with `CMAKE_AUTOMOC ON` and `#include "main.moc"` for a `Q_OBJECT` class defined in `main.cpp`).

### 10. Additional `Q_PROPERTY` attributes & `Q_PROPERTY` vs. `QProperty`

| Attribute | Purpose |
|---|---|
| `READ` / `WRITE` / `NOTIFY` | Getter, setter, change signal |
| `MEMBER` | Direct member binding (bypasses custom setter validation) |
| `CONSTANT` / `FINAL` | Immutable after construction / not meant to be overridden |
| `RESET` | Restores default value (`resetUpdateInterval()`) |
| `DESIGNABLE` / `SCRIPTABLE` / `STORED` | Tooling, script exposure, serialization hints |
| `BINDABLE` | Exposes Qt 6 `QBindable` interface |

*(Do not confuse the **`Q_PROPERTY` macro** with Qt 6's reactive **`QProperty<T>`** template class for dependency-tracked bindings.)*

### 11. Knowledge check
1. Does `Q_PROPERTY` automatically create a member variable?
2. What is `QMetaObject` used for?
3. What is the role of `NOTIFY` in `Q_PROPERTY`?
4. How does a dynamic property differ from a declared `Q_PROPERTY`?
5. Why is `QMetaProperty` useful for generic tools (property editors, settings panels)?

### 12. Lesson recap
`Q_PROPERTY` exposes encapsulated state as runtime metadata, `QMetaObject` and `QMetaProperty` inspect and manipulate it generically, dynamic properties attach ad-hoc runtime tags, and `Q_INVOKABLE` exposes methods for dynamic invocation.

**Next up:** Lesson 45: Qt Object Ownership, Parent-Child Relationships & Memory Management — Deep Dive (connects to [B2 — Memory and Ownership](../B2_Memory_and_Ownership/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
