# A6 Basic Qt Classes

## Lesson 38: `QVariant` & `QMetaType` — How Qt Handles Unknown Data Types

*(Continuing from [B1 — Lesson 37: Qt Properties Deep Dive](../../PART_B_Intermediate/B1_QObject/reading.md#lesson-37-qt-properties-deep-dive--read-write-notify-member-constant-final--dynamic-properties))*

### 1. The problem: Generic systems handle varying data types
A system monitor collects `double` (CPU), `int` (RAM), `QString` (network status), `bool` (connected), and `QDateTime`. Fixed-type arrays (`int[]` or `double[]`) cannot store mixed types in one generic container or settings API.

### 2. Why `QVariant` exists
`QVariant` is Qt's type-safe, type-aware value container capable of holding any supported type one at a time while tracking what type it currently stores:

```cpp
QVariant value = 25;              // holds int
value = QString("Hello");         // now holds QString
value = true;                     // now holds bool
```

### 3. Inspecting `QVariant`
`qDebug() << value;` prints both the stored type and value (e.g., `QVariant(int, 100)`, `QVariant(QString, "Hello Qt")`).

### 4. `QVariant` vs. `void*`

| `void*` | `QVariant` |
|---|---|
| Stores an untyped raw address | Stores a supported value by value |
| Does not know what type it points to | Tracks its stored `QMetaType` |
| Incorrect `static_cast` causes UB | Type-aware extraction and validated conversions |

### 5. Extracting values & validating conversions
`QVariant` provides `toInt()`, `toDouble()`, `toBool()`, `toString()`, `toLongLong()`, `toFloat()`, `toDate()`, `toDateTime()`, `toByteArray()`, `toList()`, `toMap()`, etc.

**Always check `&ok` when invalid input matters** (`"Hello"` fails `toInt(&ok)`, returning `0` and `ok == false`):

```cpp
QVariant value = QString("Hello");
bool ok = false;
int result = value.toInt(&ok); // result == 0, ok == false
```

### 6. Type conversion vs. type identity
Calling `value.toInt()` on `QVariant(QString("100"))` returns `100` without mutating `value`'s stored type—`value.metaType().name()` remains `"QString"`.

### 7. `canConvert<T>()` vs. content validity
`value.canConvert<int>()` asks whether a conversion rule exists between the stored type (`QString`) and `int` (returns `true` for `"Hello"` too!). Use `toInt(&ok)` to verify whether the specific *content* converted cleanly.

### 8. `metaType()` — inspecting a value's runtime type
In Qt 6, query the stored type with `value.metaType()`:

```cpp
QVariant value = 42;
qDebug() << value.metaType().name(); // "int"
```

### 9. `QVariant` vs. `QMetaType`
- **`QVariant`** = the package holding the actual value (`42`).
- **`QMetaType`** = the type descriptor describing that type (`name()`, `sizeOf()`, `isValid()`, construction/destruction info).

### 10. Custom types: `Q_DECLARE_METATYPE` & `qRegisterMetaType`
To store and pass custom structs (like `SensorReading`) through `QVariant` or queued signals:
- **`Q_DECLARE_METATYPE(SensorReading)`** (placed in header after the struct definition) makes the type known to Qt's compile-time metatype machinery for `QVariant::fromValue()` / `.value<T>()`.
- **`qRegisterMetaType<SensorReading>("SensorReading")`** registers the type with Qt's runtime registry where required (especially queued signal/slot connections carrying custom types).

### 11. Storing and recovering custom data
```cpp
SensorReading reading{1, 36.5};
QVariant value = QVariant::fromValue(reading);
SensorReading extracted = value.value<SensorReading>();
```

### 12. `QVariantList` and `QVariantMap`
- **`QVariantList`** (`QList<QVariant>`): positional collection of mixed-type values (`values[0].toDouble()`).
- **`QVariantMap`** (`QMap<QString, QVariant>`): named key-value map (`systemInfo["cpuUsage"] = 45.5;`).

### 13. `QVariant` in `QSettings`
`QSettings::setValue("windowWidth", 1200)` and `settings.value("windowWidth", 1000).toInt()` use `QVariant` so one API handles strings, numbers, booleans, lists, and defaults cleanly.

### 14. `QVariant` in signals/slots vs. typed signals
Generic logging/plugin pipelines can pass `QVariant` (`void dataReady(QVariant data)`), **but prefer strongly typed signals** (`void cpuUsageChanged(double)`) whenever the data type is known so the compiler checks types.

### 15. `QVariant` vs. `QList<T>` vs. `QVariantList` vs. `QVariantMap`
- `QVariant` → one flexible value
- `QList<T>` → multiple values of known type `T`
- `QVariantList` → multiple values of varying types
- `QVariantMap` → named (`QString` key) values of varying types

### 16. `QVariant` vs. `std::variant`
- **`std::variant<int, double, std::string>`** (C++17): closed compile-time set of alternatives (`std::visit` / `std::get`).
- **`QVariant`**: open to Qt's metatype ecosystem (`QSettings`, `Q_PROPERTY`, `QVariantMap`, queued Qt signals).

### 17. When to use `QVariant`
Use native types (`double`, `int`, `bool`, `QString`, `QList<int>`) whenever the type is known. Reserve `QVariant` / `QVariantList` / `QVariantMap` for generic settings, property inspection, unknown API payloads, and plugin metadata.

### 18. Mini-project — generic system info container
See [lesson38_qvariant_metatype/](examples/lesson38_qvariant_metatype/) for a runnable demo combining `QMetaType`, custom `SensorReading`, and iterating a `QVariantMap` of system metrics.

### 19. Valid vs. invalid `QVariant`
Default-constructed `QVariant value;` has `value.isValid() == false`. Check `if (value.isValid())` before assuming a setting or property lookup found an entry. *(Note: a `QVariant` holding a null `QString` still has a valid type—`isValid()` checks whether a value/type is stored, not domain meaningfulness.)*

### 20. Common mistakes
1. Assuming `QVariant` can only hold one fixed type.
2. Assuming `toInt()` changes the stored type inside the `QVariant`.
3. Calling `toInt()` without checking `&ok` when invalid input is possible.
4. Replacing known strong types (`double cpu`) with `QVariant` everywhere.
5. Confusing `QMetaObject` (class metadata for `QObject` subclasses) with `QMetaType` (type metadata for C++/Qt value types).

### 21. Practice exercises
Starter folder: [lesson38_qvariant_practice/](exercises/lesson38_qvariant_practice/)

1. **Basic `QVariant`:** Store `500`, print value & `metaType().name()`, convert to `double`, reassign `"Qt Learning"`, and print the new type name.
2. **Conversion:** Convert `"1234"` and `"Hello"` to `int` with `&ok` and inspect both results.
3. **`QVariantList`:** Store `25`, `45.5`, `true`, `"Connected"` and extract each with its typed converter.
4. **`QVariantMap`:** Store `name="MyPC"`, `cpu=65.5`, `ram=16`, `isOnline=true` and retrieve each by key.
5. **Custom type:** Register `struct Employee { QString name; int age; };` with `Q_DECLARE_METATYPE`, wrap with `QVariant::fromValue()`, and extract with `.value<Employee>()`.
6. **Architecture reflection:** Decide when a plugin monitor should communicate with `double`, `QVariant`, or `QVariantMap`.

### 22. Lesson recap

| Tool | Purpose |
|---|---|
| `QVariant` | Type-aware box holding one supported value |
| `QMetaType` | Runtime type metadata & operations |
| `QVariantList` / `QVariantMap` | Positional / named collections of flexible values |
| `Q_DECLARE_METATYPE` / `qRegisterMetaType` | Compile-time / runtime custom type registration |

**Next up:** Lesson 39: Qt Containers — `QList`, `QVector`, `QMap`, `QHash`, `QSet`, Iterators, and Algorithms (connects to [B3 — Containers and Views](../../PART_B_Intermediate/B3_Containers_and_Views/reading.md)).

---

## Lesson 41: `QTimer` and Qt Event Processing — Building Live, Updating Applications

*(Continuing from [B3 — Lesson 40: Qt Containers Deep Dive](../../PART_B_Intermediate/B3_Containers_and_Views/reading.md#lesson-40-qt-containers-deep-dive--efficiency-iterators-sorting-and-filtering))*

### 1. The problem: Continuous updates without freezing the GUI
A System Monitor must refresh CPU, RAM, and disk metrics automatically every second without freezing buttons, menus, or window repaints.

### 2. Why `while (true)` and `QThread::sleep()` fail in the GUI thread
Putting `while (true)` inside `main()` prevents `app.exec()` from ever running—and even calling `QThread::sleep(1)` inside a GUI-thread loop blocks Qt's event loop so the window cannot repaint or respond to clicks.

### 3. Why GUI apps need an event loop (`app.exec()`)
`return app.exec();` starts Qt's event loop, which waits for OS/UI/timer events (mouse clicks, key presses, repaints, resizes, timer expirations) and dispatches them to the appropriate receivers.

### 4. `QTimer` — non-blocking scheduled execution
`QTimer` integrates with the event loop to emit `timeout()` at requested millisecond intervals without blocking the thread:

```cpp
QTimer timer;
QObject::connect(&timer, &QTimer::timeout, []() {
    qDebug() << "One second passed!";
});
timer.start(1000); // 1000 ms = 1 second
```

A running event loop in the timer's owning thread is required for `timeout()` to fire normally.

### 5. Internal flow & timing accuracy
`timer.start(1000)` registers a timer with the thread's event dispatcher. When due, the event loop processes the timer event and emits `timeout()`. Intervals are **approximate**, not hard real-time guarantees—OS load, other events, or a slow slot can delay delivery.

### 6. Repeating vs. single-shot timers
- **Repeating (default):** `timer.start(1000);` fires periodically (dashboards, clocks, polling).
- **Single-shot:** `QTimer::singleShot(3000, callback);` (or `timer.setSingleShot(true);`) fires once after a delay.

### 7. Controlling a `QTimer`
- `timer.start(1000);` / `timer.stop();`
- `timer.isActive()` — check if running
- `timer.interval()` / `timer.setInterval(2000);`

### 8. Real-time clock & context-object safety
When connecting `timeout()` to a lambda that updates a `QLabel *timeLabel`, pass `timeLabel` as the **context object** (3rd argument to `connect`) so Qt automatically disconnects if `timeLabel` is destroyed:

```cpp
QObject::connect(timer, &QTimer::timeout, timeLabel, [timeLabel]() {
    timeLabel->setText(QTime::currentTime().toString("hh:mm:ss"));
});
```

### 9. Critical rule: `QTimer` does NOT move heavy work off the GUI thread
`QTimer` schedules *when* a slot runs, not *which thread* runs it. A 10-second computation inside a GUI-thread timer slot still freezes the entire UI—offload heavy work to worker threads/concurrency instead.

### 10. Ownership & class design (`MainWindow`)
- Stack `QTimer timer;` → scope-bound lifetime.
- Heap `new QTimer(this)` / `new QTimer(&window)` → parent-child lifetime tied to `MainWindow`.

Encapsulate the timer, label, and `updateTime()` slot cleanly inside `MainWindow` rather than crowding `main()`.

### 11. Timer precision types & zero-interval timers
- `Qt::PreciseTimer` — strives for millisecond precision without firing early.
- `Qt::CoarseTimer` — trades minor slack to save power/system overhead (often ideal for UI refreshes).
- `Qt::VeryCoarseTimer` — coarse second-level accuracy.
- `timer.start(0)` — fires whenever the event loop has no pending higher-priority events; avoid continuous zero timers unless intentionally chunking work, as they can burn CPU.

### 12. Thread affinity rule
Every `QTimer` has thread affinity—start and stop a timer from the thread that owns it (and ensure that thread runs an event loop if the timer lives in a worker thread).

### 13. Mini-project — Live System Monitor simulation
See [lesson41_live_system_monitor/](examples/lesson41_live_system_monitor/) (`MainWindow.h`, `MainWindow.cpp`, `main.cpp`) simulating CPU readings every 1s with `QRandomGenerator`, keeping the latest 10 samples in `QList<int>`, and updating `QLabel`s.

### 14. Common mistakes & `QTimer` vs. `QElapsedTimer`

| Mistake | Fix |
|---|---|
| `while (true)` / `sleep()` in GUI thread | Use `QTimer` with `app.exec()` |
| Heavy computation inside timeout slot | Move heavy work to a worker thread |
| Forgetting `start()` / `stop()` | Explicitly manage active state |
| Starting/stopping timer from wrong thread | Operate from the timer's owning thread |
| Using `QTimer` to measure elapsed duration | Use **`QElapsedTimer`** (`elapsed.start()`, `elapsed.elapsed()`) |

- **`QTimer`** → schedules future/periodic callbacks.
- **`QElapsedTimer`** → measures how much time elapsed.

### 15. Practice exercises
Starter folder: [lesson41_qtimer_practice/](exercises/lesson41_qtimer_practice/)

1. **Digital clock:** Display current time updating every second, with **Start** and **Stop** buttons.
2. **Countdown timer:** Count down `10 → 1` and print `"Time's up!"`, then stop the timer.
3. **Extended System Monitor:** Add simulated RAM & Disk labels, a 2-second refresh interval, and Start/Stop Monitoring buttons.
4. **Thought question:** If a timer fires every 1s but its slot blocks for 5s, what happens to the GUI and why?

### 16. Self-check quiz
1. What is the primary purpose of `QTimer`?
2. What does `app.exec()` do?
3. What happens if a `timeout` slot blocks the GUI thread for 10 seconds?
4. What does `QTimer::singleShot()` do?
5. Which class measures elapsed time (`QTimer` vs. `QElapsedTimer`)?

### 17. Lesson recap
- `QApplication::exec()` runs the event loop.
- `QTimer` schedules `timeout()` events non-blockingly through that loop.
- Keep timeout slots fast so the GUI remains responsive.

**Next up:** Lesson 42: Qt Events Deep Dive — `QEvent`, Event Filters, Mouse/Keyboard Events, and Custom Events (connects to [B1 — QObject](../../PART_B_Intermediate/B1_QObject/reading.md)).

---

## Connect it
