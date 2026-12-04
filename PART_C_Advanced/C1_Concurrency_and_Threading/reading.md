# C1 Concurrency and Threading

## 1. Learn it

---

## Lesson 54: Qt Concurrent — Running Background Tasks Without Managing Threads Manually

Why heavy tasks freeze a Qt GUI, how asynchronous programming, concurrency, and parallelism differ, and how `QtConcurrent::run()`, `QFuture<T>`, and `QFutureWatcher<T>` offload background computation onto `QThreadPool` cleanly.

### 1. The problem: Why does a GUI freeze?
If a button click runs a heavy calculation (e.g., parsing 50,000 log entries) directly inside its slot on the GUI thread:

```cpp
void MainWindow::onAnalyzeButtonClicked()
{
    analyzeLargeLogFile(); // Blocks the GUI event loop!
    ui->resultLabel->setText("Analysis completed");
}
```

The GUI thread has one execution path at a time. While it executes `analyzeLargeLogFile()`, it cannot paint, handle clicks, animate, or respond to OS pings, causing the window to freeze.

**Solution:** Move heavy computation onto a background worker thread and deliver the result back to the GUI thread asynchronously.

---

### 2. Three concepts to distinguish
| Term | Meaning | Example |
| :--- | :--- | :--- |
| **Asynchronous** | Start work and continue without blocking to wait for its completion (*how* we wait) | Start download → keep using UI → handle completion signal |
| **Concurrency** | Multiple tasks make progress over overlapping time spans (may interleave on one core) | Two tasks sharing CPU time slices |
| **Parallelism** | Multiple tasks execute simultaneously at the exact same instant on multiple CPU cores | Core 1 runs Task A while Core 2 runs Task B |

---

### 3. `QThread` vs. `QThreadPool` vs. `QtConcurrent`
| Tool | Main purpose |
| :--- | :--- |
| `QThread` | Manage a dedicated thread and its event loop |
| `QThreadPool` | Reuse worker threads for multiple queued runnable tasks |
| `QtConcurrent` | Run functions in the background with minimal thread-management boilerplate |

---

### 4. First `QtConcurrent::run()` program & `QFuture<T>`
Add `Concurrent` in `CMakeLists.txt`:

```cmake
find_package(Qt6 REQUIRED COMPONENTS Core Concurrent)
target_link_libraries(QtConcurrentDemo PRIVATE Qt6::Core Qt6::Concurrent)
```

Launch a background function with `QtConcurrent::run()`:

```cpp
#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QtConcurrent>

long long calculateSum()
{
    long long sum = 0;
    for (int i = 1; i <= 100000000; ++i) {
        sum += i;
    }
    return sum;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Starting background calculation";
    QFuture<long long> future = QtConcurrent::run(calculateSum);
    qDebug() << "Calculation started";

    future.waitForFinished(); // Console demo only — blocks the calling thread!
    qDebug() << "Result:" << future.result();

    return 0;
}
```

- Think of `QFuture<T>` as a **receipt** for an in-flight computation whose `T` result will arrive later.
- **Never call `future.waitForFinished()` or `future.result()` prematurely on the GUI thread**, because both block until the background task completes.

See the runnable console example in [examples/lesson54_qt_concurrent_sum/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson54_qt_concurrent_sum/main.cpp).

---

### 5. Non-blocking GUI updates with `QFutureWatcher<T>`
Instead of polling or blocking, attach a `QFutureWatcher<T>` in the GUI thread to receive completion and progress signals:

```cpp
auto *watcher = new QFutureWatcher<long long>(this);

connect(button, &QPushButton::clicked, this, [this, watcher]() {
    auto future = QtConcurrent::run([]() {
        long long sum = 0;
        for (int i = 1; i <= 100000000; ++i) {
            sum += i;
        }
        return sum;
    });

    watcher->setFuture(future);
});

connect(watcher, &QFutureWatcher<long long>::finished, this, [label, watcher]() {
    label->setText(QString("Result: %1").arg(watcher->result()));
});
```

- Because `watcher` lives on the GUI thread, its `finished()` slot runs safely on the GUI thread where widget updates are permitted.
- **Golden rule:** Never access or modify GUI widgets directly from a worker thread.

**Other `QFutureWatcher` signals:**
- `started()`, `finished()`
- `progressRangeChanged(int min, int max)`, `progressValueChanged(int progressValue)`, `progressTextChanged(const QString &text)` (requires computations designed to report progress)
- `resultReadyAt(int index)` (for multi-result computations)

---

### 6. Cooperative cancellation
Calling `future.cancel()` does **not** forcibly kill arbitrary C++ code running via `QtConcurrent::run()`. Qt cannot safely interrupt arbitrary instructions mid-loop.

Design cancellation cooperatively with a shared `std::atomic_bool` whose lifetime outlives the worker task:

```cpp
#include <atomic>

void analyze(std::atomic_bool &stopRequested)
{
    for (int i = 0; i < 100000000; ++i) {
        if (stopRequested.load()) {
            return;
        }
        // Perform analysis step
    }
}
```

The controller calls `stopRequested.store(true);`, and the worker exits cleanly on its next check.

---

### 7. Exceptions and `QThreadPool` scheduling
- If a background task throws an exception, `QFuture` captures it and `future.result()` / `watcher->result()` rethrows it when inspected inside `finished()`:

```cpp
try {
    auto result = watcher->result();
} catch (const std::exception &e) {
    qDebug() << "Task failed:" << e.what();
}
```

- `QtConcurrent::run()` executes tasks on `QThreadPool::globalInstance()` by default so worker threads are reused. You can adjust `QThreadPool::globalInstance()->setMaxThreadCount(4)`, keeping in mind that changing the global pool affects all tasks sharing it and too many threads hurt performance via scheduling overhead.

---

### 8. Choosing the right tool
| Requirement | Appropriate tool |
| :--- | :--- |
| Launch an external program (`ping.exe`) | `QProcess` |
| Dedicated long-lived worker with its own event loop | `QThread` |
| Reuse threads across queued `QRunnable` jobs | `QThreadPool` |
| Run a C++ function in the background and get a `QFuture` | `QtConcurrent::run()` |

---

### 9. Knowledge check
1. Why can a Qt GUI freeze when a large calculation runs inside a button's `clicked` handler?
2. What does `QFuture<long long>` represent?
3. What is the purpose of `QFutureWatcher`?
4. Is it safe to update a `QPushButton` directly from a worker thread?
5. Does `QFuture::cancel()` forcibly stop arbitrary code started with `QtConcurrent::run()`?

**Next up:** Lesson 55: Advanced Qt Concurrent — Multiple Tasks (`mapped`, `mappedReduced`), `QPromise` Progress Reporting, `QFutureSynchronizer`, and Safe Background Work.

---

## Lesson 55: Advanced Qt Concurrent (Multiple Tasks, `QPromise`, `mapped`/`mappedReduced`, & Thread Safety)

Scaling from a single `QtConcurrent::run()` call to independent concurrent tasks, combining futures with `QFutureSynchronizer`, reporting progress safely with `QPromise<T>` or atomics, transforming collections with `mapped()` and `mappedReduced()`, and preventing data races on shared mutable state.

### 1. Independent concurrent tasks
If multiple operations (e.g., CPU stats, memory stats, log analysis) do **not** depend on each other's outputs, submit them as independent futures so `QThreadPool` can schedule them across available worker threads:

```cpp
QFuture<int> cpuFuture    = QtConcurrent::run(calculateCpuUsage);
QFuture<int> memoryFuture = QtConcurrent::run(calculateMemoryUsage);
QFuture<int> logFuture    = QtConcurrent::run(analyzeLogs);
```

> **Note:** Submitting three tasks does not guarantee all three run simultaneously right away—actual parallelism depends on available threads in the pool and CPU cores.

---

### 2. Coordinating multiple futures (`QFutureSynchronizer`)
`QFutureSynchronizer<T>` collects related futures so you can wait for all of them together:

```cpp
QFutureSynchronizer<int> synchronizer;
synchronizer.addFuture(QtConcurrent::run(calculateCpuUsage));
synchronizer.addFuture(QtConcurrent::run(calculateMemoryUsage));
synchronizer.addFuture(QtConcurrent::run(analyzeLogs));

synchronizer.waitForFinished(); // Blocks calling thread — ok in console/worker code, NOT GUI slots
```

In GUI slots, track completion asynchronously with `QFutureWatcher` rather than calling `waitForFinished()`.

---

### 3. Progress reporting from background work
`QtConcurrent::run()` on an ordinary function cannot automatically infer percentage completion. Two safe patterns:

1. **Shared `std::shared_ptr<std::atomic_int>` + GUI `QTimer`:** worker writes `progress->store(i + 1)` atomically; a `QTimer` on the GUI thread polls `progress->load()` to update `QProgressBar` safely without touching GUI widgets from the worker thread.
2. **`QPromise<T>` (Qt 6):** the promise-based `QtConcurrent::run()` overload passes `QPromise<T> &promise` to your task so it can publish both progress and results directly to `QFuture` / `QFutureWatcher`:

```cpp
void calculate(QPromise<int> &promise)
{
    promise.setProgressRange(0, 100);
    int result = 0;

    for (int i = 0; i < 100; ++i) {
        result += i;
        promise.setProgressValue(i + 1);
    }

    promise.addResult(result);
}

QFuture<int> future = QtConcurrent::run(calculate);
```

Attach `QFutureWatcher<int>` and connect `progressValueChanged` and `finished` on the receiver's thread.

---

### 4. Processing collections: `mapped()` and `mappedReduced()`
- **`QtConcurrent::run()`** runs one task.
- **`QtConcurrent::mapped(seq, fn)`** applies `fn` to every element in a sequence and collects all results (`future.results()`):

```cpp
int square(int number) { return number * number; }

QList<int> numbers = {1, 2, 3, 4, 5};
QFuture<int> future = QtConcurrent::mapped(numbers, square);
future.waitForFinished();
QList<int> results = future.results(); // {1, 4, 9, 16, 25}
```

- **`QtConcurrent::mappedReduced<Result>(seq, mapFn, reduceFn)`** splits work into two stages—**Map** transforms each element, and **Reduce** combines intermediate values into one final summary:

```cpp
int isError(const QString &line) { return line.contains("ERROR") ? 1 : 0; }
void addCount(int &total, int value) { total += value; }

QFuture<int> future = QtConcurrent::mappedReduced<int>(logs, isError, addCount);
future.waitForFinished();
qDebug() << "Errors:" << future.result();
```

---

### 5. Protecting shared mutable data (preventing data races)
If two worker threads increment an ordinary `int totalErrors = 0;` concurrently without synchronization, updates are lost and C++ exhibits **undefined behavior (a data race)**.

Two standard fixes:
- **Atomic variable:** `std::atomic_int totalErrors = 0; totalErrors.fetch_add(1);`
- **Mutex + scoped locker:**

```cpp
QMutex mutex;
int totalErrors = 0;

void incrementErrors()
{
    QMutexLocker locker(&mutex);
    ++totalErrors;
}
```

See [examples/lesson55_concurrent_patterns/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson55_concurrent_patterns/main.cpp) for a runnable console demo combining `QFutureSynchronizer`, `QPromise` + `QFutureWatcher`, `mapped()`, and `mappedReduced()`.

---

### 6. Choosing the right Qt Concurrent tool
| Situation | Recommended tool |
| :--- | :--- |
| One simple background calculation | `QtConcurrent::run()` |
| Multiple independent calculations | Multiple `run()` calls / `QFutureSynchronizer` |
| Transform every element in a sequence | `QtConcurrent::mapped()` |
| Transform and aggregate into one value | `QtConcurrent::mappedReduced()` |
| Publish progress + result from a custom task | `QPromise<T>` + `QFutureWatcher<T>` |
| Dedicated long-running thread with event loop | `QThread` |
| External executable | `QProcess` |

> **Rule of thumb:** Avoid spawning background tasks for tiny operations whose scheduling overhead exceeds the work itself.

---

### 7. Knowledge check
1. CPU usage, memory usage, and log statistics do not depend on one another. What is a sensible way to execute them?
2. What does `QtConcurrent::mapped()` do?
3. What is the purpose of `QPromise`?
4. Two threads increment the same ordinary `int` without synchronization. What can happen?
5. Why shouldn't you call `waitForFinished()` inside a GUI button handler for a long task?

**Next up:** Lesson 56: Qt Concurrent Internals and Advanced Thread-Pool Management.

---

## Lesson 56: Qt Concurrent Internals & Advanced `QThreadPool` Management

How `QThreadPool` schedules tasks onto a bounded pool of reusable worker threads, how `QRunnable` works underneath `QtConcurrent`, how to isolate pools for different workloads, and why blocking pool workers causes thread starvation or deadlock.

### 1. Why reuse threads instead of creating one per task?
Creating an OS thread per operation (e.g., 100 threads for 100 files/checks) wastes memory and scheduling overhead without creating extra CPU cores. A **`QThreadPool`** keeps a bounded set of worker threads and pulls queued tasks as workers become free.

---

### 2. `QThreadPool` and `QRunnable`
`QRunnable` packages a task (`virtual void run() = 0;`) for execution on a `QThreadPool`:

```cpp
#include <QDebug>
#include <QRunnable>
#include <QThread>
#include <QThreadPool>

class MyTask : public QRunnable
{
public:
    void run() override
    {
        qDebug() << "Task running on:" << QThread::currentThread();
    }
};

int main()
{
    QThreadPool pool;
    pool.setMaxThreadCount(3);
    pool.start(new MyTask);
    pool.waitForDone(); // Console/shutdown use only — blocks calling thread
    return 0;
}
```

- **Auto-deletion:** By default (`autoDelete() == true`), `QThreadPool` automatically `delete`s a `QRunnable` after `run()` finishes. If you call `task->setAutoDelete(false)`, you own its lifetime and must not delete it while a worker is still executing it.

---

### 3. `QtConcurrent` vs. `QRunnable` vs. `QThread`
| Requirement | Suitable choice |
| :--- | :--- |
| Simple background function or function returning a value | `QtConcurrent::run()` |
| Custom task class submitted directly to a pool | `QRunnable` + `QThreadPool` |
| Dedicated control over thread counts / expiry for a category of tasks | Separate `QThreadPool` |
| Dedicated long-running thread with its own event loop | `QThread` |

---

### 4. Global pool vs. separate pools
By default, `QtConcurrent::run(fn)` submits tasks to `QThreadPool::globalInstance()`. Inspect or adjust it carefully because changes affect the whole application:

```cpp
QThreadPool *globalPool = QThreadPool::globalInstance();
qDebug() << globalPool->maxThreadCount() << globalPool->activeThreadCount();
```

For separate workload categories (e.g., high-priority monitoring vs. low-priority report generation), create dedicated pools and pass `&pool` to `QtConcurrent::run()`:

```cpp
QThreadPool monitoringPool;
monitoringPool.setMaxThreadCount(4);

QThreadPool reportPool;
reportPool.setMaxThreadCount(2);

auto future = QtConcurrent::run(&monitoringPool, []() {
    return 42;
});
```

---

### 5. Queueing, thread starvation, and pool settings
- **Queueing:** If a pool has 2 workers and 5 tasks are queued, 2 run while 3 wait; long-running tasks occupying all workers delay short queued tasks.
- **Thread starvation / deadlock:** Never let pool workers block synchronously (`future.waitForFinished()`) waiting for child tasks submitted to **the same pool**—if all workers block, queued child tasks never get a worker thread to run on. Use continuations or non-blocking coordination instead.

Key `QThreadPool` methods:
- `setMaxThreadCount()` / `maxThreadCount()` / `activeThreadCount()`
- `setExpiryTimeout(ms)` / `expiryTimeout()` (`30000` ms default; `-1` keeps idle threads alive indefinitely)
- `start()` / `tryStart()` / `waitForDone()` / `clear()` (cancels unstarted queued tasks)

---

### 6. Choosing execution model by workload
- **Shared disk I/O:** concurrent tasks still contend for the same drive.
- **CPU-bound work on 1 core:** threads time-slice rather than run truly in parallel.
- **Network waiting:** Qt's asynchronous networking APIs avoid tying up pool worker threads while waiting on sockets.

See [examples/lesson56_thread_pool_runnable/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson56_thread_pool_runnable/main.cpp) for a runnable demo combining `QRunnable` and a dedicated `QThreadPool` with `QtConcurrent::run()`.

---

### 7. Knowledge check
1. Why do we use `QThreadPool` instead of creating hundreds of OS threads?
2. What is `QRunnable`?
3. What normally happens to a `QRunnable` after completion when `autoDelete` is enabled?
4. What can happen if every pool worker blocks waiting for tasks queued in that same pool?
5. Why might creating a separate `QThreadPool` be useful?

**Next up:** Lesson 57: Qt Concurrent Advanced Patterns — Task Dependencies, Continuations, and Coordinating Background Work.

---

## Lesson 57: Task Dependencies, Continuations & Coordinating Background Work (`then()`, `onFailed()`)

Designing workflows where tasks depend on earlier results without blocking the GUI or worker threads—using `QFuture::then()`, failure propagation with `onFailed()`, fan-in watchers/coordinators, and task graphs.

### 1. Independent vs. dependent tasks
- **Independent tasks:** e.g., collecting CPU, Memory, and Disk metrics simultaneously—none needs another's result, so they can run concurrently.
- **Dependent tasks:** generating the final System Health Report cannot start until all three metrics are ready.

Blocking on `.waitForFinished()` for each future on the GUI thread freezes the UI; blocking pool workers inside the same pool risks starvation. Design workflows so completions trigger the next step asynchronously.

---

### 2. Future continuations with `QFuture::then()`
A **continuation** runs after a previous `QFuture` completes and receives its result directly:

```cpp
QFuture<int> future = QtConcurrent::run([]() {
    return 100 + 200;
});

QFuture<void> nextFuture = future.then([](int result) {
    qDebug() << "Result:" << result;
});
```

Chaining multiple `then()` calls builds an asynchronous data pipeline (`Collect -> Parse -> Report`):

```cpp
auto reportFuture = QtConcurrent::run([]() {
    return QString("CPU:45;Memory:70");
}).then([](const QString &data) {
    return data.split(';');
}).then([](const QStringList &values) {
    return QString("Report generated: %1 entries").arg(values.size());
});
```

> **Thread-context warning:** `then()` does **not** automatically execute on the GUI thread! Unless you pass a `QObject` context (`future.then(receiver, lambda)`) whose thread owns an active event loop, the continuation may run on a worker thread or the finishing thread. Choose context explicitly and ensure the context object outlives the continuation.

---

### 3. Handling asynchronous errors with `QFuture::onFailed()`
If a background stage throws an exception, `QFuture` propagates that failure along the chain until handled via `onFailed()`:

```cpp
auto safeFuture = QtConcurrent::run([]() -> QString {
    throw std::runtime_error("Cannot open file");
}).onFailed([](const std::exception &e) {
    qWarning() << "Error:" << e.what();
    return QString("Fallback report");
});
```

Note that `onFailed()` must return a value convertible to the `QFuture`'s result type (e.g., `QString` for `QFuture<QString>`, or `void` for `QFuture<void>`).

---

### 4. Fan-in coordination & task graphs
When multiple independent tasks (CPU, Memory, Disk) must all complete before assembling one report:
1. **Separate `QFutureWatcher`s + completion counter:** connect each watcher's `finished()` signal to increment `completedTasks`; once `completedTasks == 3`, combine all three results.
2. **Dedicated Coordinator `QObject`:** encapsulates starting tasks, tracking completion, handling failures, and emitting a single `reportReady` signal—keeping `MainWindow` focused on presentation rather than concurrency wiring.

This models a **task graph** (nodes = tasks, edges = data dependencies).

---

### 5. Continuations do not eliminate data races
Chaining with `then()` only orders **dependent** steps; two sibling tasks or continuations running concurrently and writing to the same shared variable (`total += 10`) still cause a data race.

**Safer pattern:** Let each worker compute and return its own independent value (`Result A`, `Result B`, `Result C`) and combine them once inside the final coordinator stage instead of mutating shared state.

See [examples/lesson57_continuations_coordinator/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson57_continuations_coordinator/main.cpp) for a runnable demo showing a `then()` / `onFailed()` pipeline alongside an event-driven multi-task fan-in coordinator.

---

### 6. Quick reference & knowledge check
| Situation | Suitable approach |
| :--- | :--- |
| Task B depends on Task A's output | `QFuture::then()` |
| Handle exceptions in a future chain | `QFuture::onFailed()` |
| Run independent operations concurrently | Multiple futures |
| React cleanly in UI/coordinator when tasks finish | `QFutureWatcher` |
| Coordinate fan-in workflows | Dedicated Coordinator `QObject` / task graph |
| Transform and combine a sequence | `QtConcurrent::mappedReduced()` |

**Knowledge check:**
1. What is a continuation?
2. Task A collects CPU data, and Task B generates a report using Task A's result. Are they independent or dependent?
3. Does `QFuture::then()` always run on the GUI thread?
4. If two continuations modify the same ordinary integer concurrently, is that automatically safe?
5. What is a task graph?

**Next up:** Lesson 58: `QtConcurrent` vs. `QThread` — Choosing the Right Architecture for Real Applications.

---

## Lesson 58: `QtConcurrent` vs. `QThread` (Choosing the Right Concurrency Architecture)

Distinguishing **task-based background work** (`QtConcurrent::run()`, `QThreadPool`) from **long-lived event-driven worker services** (`QThread` + `moveToThread()`), plus avoiding the most common Qt threading pitfalls.

### 1. Not all background work is the same
| Operation | Behavior | Best tool |
| :--- | :--- | :--- |
| Calculate stats / analyze log file | Starts with inputs, computes, returns result, finishes (**task-based**) | `QtConcurrent::run()` |
| Queue many independent short jobs | Reuse limited worker threads without per-task OS threads | `QThreadPool` |
| Continuously monitor hardware / handle queued commands | Long-lived service receiving timers, sockets, and signals (**worker-object**) | `QThread` + worker `QObject` |
| Launch external CLI utility (`ping`, `ipconfig`) | Runs a separate OS executable asynchronously | `QProcess` |

---

### 2. Task-based work with `QtConcurrent::run()`
When an operation follows `input -> compute -> return result -> finish` (e.g., averaging 10,000 response times), `QtConcurrent::run()` avoids managing thread objects manually:

```cpp
QList<int> responseTimes = {120, 150, 180, 100, 200};
QFuture<double> future = QtConcurrent::run([responseTimes]() {
    return calculateAverage(responseTimes);
});
```

Retrieve the result cleanly in the GUI thread via `QFutureWatcher` or a `then()` continuation.

---

### 3. Dedicated event-driven services with `QThread` (`moveToThread()`)
When an object must live in the background continuously—processing timers, queued slots, socket notifications, or start/stop commands—use the **worker-object pattern**:

```cpp
class DeviceWorker : public QObject
{
    Q_OBJECT
public slots:
    void startMonitoring() { /* set up QTimer or async I/O */ }
    void stopMonitoring()  { /* stop timer and emit stopped */ }
signals:
    void statusChanged(QString status);
};

// Setup in controller (e.g., MainWindow):
QThread *thread = new QThread(this);
DeviceWorker *worker = new DeviceWorker(); // MUST have NO parent before moveToThread!

worker->moveToThread(thread);

connect(thread, &QThread::started,  worker, &DeviceWorker::startMonitoring);
connect(thread, &QThread::finished, worker, &QObject::deleteLater);

thread->start();
```

**Why `moveToThread()` works (and two rules):**
1. **`moveToThread()` changes thread affinity, not memory location:** queued signals/slots and posted events for `worker` now dispatch on `thread`'s event loop (`QThread::run()` calls `exec()` by default).
2. **Parentless rule:** You generally cannot move a `QObject` that already has a parent; keep `worker` parentless and schedule its deletion via `&QThread::finished -> &QObject::deleteLater`.
3. **Never block a worker's event loop with `while (true)`:** An infinite loop inside a worker slot prevents `stopMonitoring()` or timer events from ever being dispatched on that thread. Use `QTimer` or async APIs so control returns to `exec()`.

---

### 4. Critical distinction: `QThread` controller vs. worker thread
`QThread *thread = new QThread(this);` creates the `QThread` **controller object** in the creator's thread (usually the GUI thread), while `worker`'s slots execute inside the **new worker thread** after `thread->start()`. Subclassing `QThread` and overriding slots on the `QThread` subclass is error-prone because slots on the `QThread` instance itself run in the creator thread, not the new thread—making the `moveToThread()` worker-object pattern much clearer.

---

### 5. Comparison: `QtConcurrent` vs. `QThread` + worker
| Feature | `QtConcurrent` | `QThread` + worker |
| :--- | :--- | :--- |
| Main purpose | Discrete background tasks | Dedicated thread with event loop |
| Typical lifetime | Task-based | Long-lived service |
| Thread management | Automatic via pool | Explicit (`start()`, `quit()`, `wait()`) |
| Result delivery | `QFuture` / `QFutureWatcher` | Signals & slots |
| Pool reuse | Yes | Dedicated OS thread |

---

### 6. Common mistakes to avoid
1. Running heavy calculations directly on the GUI thread (freezes UI).
2. Touching GUI widgets directly from worker threads.
3. Assuming creating a `QThread` automatically runs arbitrary code asynchronously.
4. Writing an infinite `while (true)` loop inside a worker slot (starves its event loop).
5. Destroying a worker or `QThread` before `quit()` + `wait()` completes cleanly.
6. Spawning a brand-new OS thread for every tiny task instead of using `QThreadPool`.

See [examples/lesson58_worker_vs_concurrent/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson58_worker_vs_concurrent/main.cpp) for a runnable Qt 6 Core example combining a one-shot `QtConcurrent::run()` calculation with a `QThread` + `moveToThread()` timer-driven worker and clean shutdown.

---

### 7. Knowledge check
1. You need to calculate the average of 10,000 values and return one result. Which is the better starting point (`QtConcurrent::run()`, permanent `QThread`, `QProcess`)?
2. You need a background object that continuously receives queued commands and timer events. Which approach fits best?
3. What does `moveToThread()` change?
4. Where does a `QThread` object normally live when created inside `MainWindow`?
5. You need to launch an external executable (`ping`). Which Qt class is designed for this?

**Next up:** Lesson 59: Qt Synchronization — `QMutex`, `QReadWriteLock`, `QSemaphore`, and `QWaitCondition`.

---

## Lesson 59: Qt Synchronization (Protecting Shared Data Between Threads)

Preventing race conditions and C++ data races when multiple threads access shared state—using `QMutex`/`QMutexLocker`, `QReadWriteLock`, `QSemaphore`, `QWaitCondition`, and `std::atomic`.

### 1. Race condition vs. data race
Even a simple `++totalEvents;` reads, increments, and writes back—so two threads interleaving can lose updates (both reading `100` and writing `101` instead of `102`).
- **Race condition:** program correctness depends on unpredictable thread timing/order.
- **Data race:** conflicting unsynchronized accesses to the same memory location where at least one writes—**undefined behavior** in C++.

---

### 2. `QMutex` and RAII `QMutexLocker`
Protect shared critical sections with `QMutex` + `QMutexLocker`:

```cpp
class EventCounter
{
private:
    int totalEvents = 0;
    QMutex mutex;

public:
    void increment()
    {
        QMutexLocker locker(&mutex); // Locks on construction, unlocks automatically on scope exit
        ++totalEvents;
    }

    int getTotal()
    {
        QMutexLocker locker(&mutex);
        return totalEvents;
    }
};
```

**Why prefer `QMutexLocker` over manual `lock()` / `unlock()`?** Early `return`s or thrown exceptions leave a manually locked `QMutex` stuck forever. RAII guarantees release on scope exit.

---

### 3. Deadlocks and lock best practices
A **deadlock** occurs when Thread A holds Lock 1 waiting for Lock 2, while Thread B holds Lock 2 waiting for Lock 1.

**Prevention rules:**
- Always lock multiple mutexes in a consistent global order.
- Keep critical sections short; avoid calling arbitrary callbacks/unknown functions while holding a lock.
- Never block the GUI thread waiting on a lock held by a worker that needs the GUI thread.
- Use `mutex.tryLock()` or `mutex.tryLock(100)` when non-blocking/timed attempts are needed.
- `QMutex` is non-recursive by default; use `QRecursiveMutex` only when recursion genuinely demands it.

---

### 4. `QReadWriteLock` — Multiple readers, one writer
When many reader threads inspect metrics while writes are infrequent, `QReadWriteLock` allows concurrent reading (`QReadLocker`) while keeping writes exclusive (`QWriteLocker`):

```cpp
class MetricsStore
{
private:
    QReadWriteLock lock;
    int cpuUsage = 0;
    int memoryUsage = 0;

public:
    void update(int cpu, int memory)
    {
        QWriteLocker locker(&lock);
        cpuUsage = cpu;
        memoryUsage = memory;
    }

    void printSnapshot()
    {
        QReadLocker locker(&lock);
        qDebug() << "CPU:" << cpuUsage << "| Memory:" << memoryUsage;
    }
};
```

> **Note:** Benchmark before assuming `QReadWriteLock` beats `QMutex`; under heavy reading, writers can also experience starvation depending on contention.

---

### 5. `QSemaphore` — Bounded concurrency permits
`QSemaphore` controls how many threads can access a resource simultaneously (e.g., max 3 concurrent file analyses):

```cpp
QSemaphore fileSlots(3);

void analyzeFile()
{
    fileSlots.acquire();   // Blocks until a permit is available
    // Perform file analysis (in production, wrap acquire/release in RAII)
    fileSlots.release();   // Always release even on early returns/errors
}
```

`tryAcquire()` attempts permit acquisition without waiting, and `acquire(n)` / `release(n)` manage multiple permits at once.

---

### 6. `QWaitCondition` — Event-less sleep until a condition changes
Instead of CPU-burning busy loops (`while (queue.isEmpty()) {}`), use `QWaitCondition` with a `QMutex` so consumers sleep until producers enqueue work:

```cpp
class WorkQueue
{
private:
    QMutex mutex;
    QWaitCondition condition;
    QQueue<int> tasks;

public:
    void addTask(int task)
    {
        {
            QMutexLocker locker(&mutex);
            tasks.enqueue(task);
        }
        condition.wakeOne(); // Or wakeAll()
    }

    int getTask()
    {
        QMutexLocker locker(&mutex);
        while (tasks.isEmpty()) { // Always re-check in a while loop!
            condition.wait(&mutex);
        }
        return tasks.dequeue();
    }
};
```

**Why `condition.wait(&mutex)` and a `while` loop?**
- `wait(&mutex)` atomically releases `mutex`, puts the thread to sleep, and reacquires `mutex` upon waking so the producer can lock `mutex` and enqueue work.
- Spurious wakeups or another consumer grabbing the item mean waking does **not** guarantee `tasks` is non-empty—always loop with `while`, never `if`.

---

### 7. `std::atomic` vs. mutexes
| Tool | Best suited for |
| :--- | :--- |
| `std::atomic<T>` | Single independent counters/flags (`fetch_add`, `load`, `store`) |
| `QMutex` | Exclusive access to multi-field invariants / consistent snapshots |
| `QReadWriteLock` | Frequent concurrent readers + occasional exclusive writers |
| `QSemaphore` | Limiting concurrent access to `N` permits |
| `QWaitCondition` | Sleeping until shared state guarded by a `QMutex` changes |

> **Architectural tip:** Whenever practical, avoid sharing mutable state altogether—pass immutable values across signals/slots instead.

See [examples/lesson59_synchronization_primitives/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson59_synchronization_primitives/main.cpp) for a runnable console example exercising `QMutexLocker`, `QReadWriteLock`, `QSemaphore`, and `QWaitCondition`.

---

### 8. Knowledge check
1. Two threads increment the same ordinary `int` without synchronization. What can happen?
2. Why is `QMutexLocker` safer than calling `lock()` and `unlock()` manually?
3. You have many concurrent readers and occasional writers. Which lock fits best?
4. You want at most four tasks analyzing files concurrently. How would you initialize `QSemaphore`?
5. Why must a `QWaitCondition` predicate always be checked inside a `while` loop instead of an `if` statement?

**Next up:** Lesson 60: Qt Thread Synchronization in Practice — Building a Thread-Safe Producer–Consumer Work Queue for the System Monitor.

---

## Lesson 60: Building a Thread-Safe Producer–Consumer Work Queue

Combining `QMutex`, `QMutexLocker`, `QWaitCondition`, `QQueue`, and `QSemaphoreReleaser` into a cohesive thread-safe producer–consumer pipeline with clean drain-on-stop shutdown.

### 1. Architecture & why shared state needs one lock
A producer thread discovers files and calls `addTask()`, while multiple consumer threads pull items via `getTask()`. Without synchronization, two consumers calling `dequeue()` concurrently can read the same item, corrupt queue internals, or crash.

Keep both `tasks` and `stopped` protected by the **same** `QMutex`, because whether a consumer waits or exits depends atomically on both values together.

---

### 2. `WorkQueue` design & drain-on-stop policy
```cpp
class WorkQueue
{
public:
    void addTask(const QString &task);
    bool getTask(QString &task); // true = task retrieved, false = stopped & empty
    void stop();

private:
    QQueue<QString> tasks;
    QMutex mutex;
    QWaitCondition condition;
    bool stopped = false;
};
```

Key implementation details:
1. **`addTask()`:** Locks `mutex` inside an inner `{ ... }` scope, returns early if `stopped`, enqueues the task, **releases the lock**, and then calls `condition.wakeOne()` so the woken consumer does not immediately block trying to acquire the mutex the producer still holds.
2. **`getTask()`:** Loops `while (tasks.isEmpty() && !stopped) { condition.wait(&mutex); }`. If `tasks` is still empty after exiting the loop (`stopped` is true), returns `false`; otherwise dequeues into `task` and returns `true`. Existing queued tasks finish before workers exit (**drain-on-stop**).
3. **`stop()`:** Locks `mutex`, sets `stopped = true`, releases the lock, and calls `condition.wakeAll()` so **every** sleeping consumer wakes up to check `stopped` and exit cleanly (calling `wakeOne()` could leave other threads asleep forever).

---

### 3. Consumer workers & queue lifetime
Each `Consumer : public QThread` holds a `WorkQueue &queue` reference to the single shared queue:
- Never construct separate `WorkQueue` copies per consumer.
- Ensure `WorkQueue` outlives all consumer threads (wait for all consumers to exit before `queue` leaves scope; in a GUI app, coordinate shutdown asynchronously rather than calling long blocking `wait()`s on the GUI thread).

---

### 4. Throttling active work with `QSemaphoreReleaser`
If 20 consumers exist but at most 3 should perform heavy file I/O concurrently, pair `QSemaphore` with Qt's RAII `QSemaphoreReleaser` (`<QSemaphoreReleaser>`):

```cpp
QSemaphore fileSlots(3);

void analyzeFile(const QString &file)
{
    QSemaphoreReleaser slot(fileSlots); // Acquires 1 permit; releases automatically on scope exit
    // Analyze file...
}
```

See the full runnable multi-file example in [examples/lesson60_producer_consumer_queue/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson60_producer_consumer_queue/main.cpp).

---

### 5. Knowledge check
1. Why does `getTask()` use a `while` loop instead of an `if` statement around `condition.wait(&mutex)`?
2. Why does `QWaitCondition::wait(&mutex)` release the mutex while sleeping?
3. Why does `stop()` call `wakeAll()` instead of `wakeOne()`?
4. What does a **drain-on-stop** shutdown policy mean?
5. What happens if `WorkQueue` is destroyed while consumer threads are still referencing it?

**Next up:** Lesson 61: Qt Thread Safety — GUI Thread Rules, Thread Affinity, Queued Signals, and Safe Communication Between Workers and Widgets.

---

## Lesson 61: Qt Thread Safety (GUI Thread Rules, Thread Affinity & Queued Signals)

Why GUI widgets belong exclusively to the GUI thread, how `QObject` thread affinity and `Qt::QueuedConnection` deliver cross-thread updates safely, and how to shut down `FileScanner` workers cleanly using cooperative atomic cancellation.

### 1. The golden rule of Qt GUI threads
**Create and interact with `QWidget` objects only from the GUI thread.**

`QWidget` methods (`setText()`, `setValue()`, `setEnabled()`, painting, event handling) are not thread-safe. Modifying a widget directly from a background thread while the GUI thread paints or handles events causes races and crashes.

Instead, workers compute values in the background and emit signals to send data back to the GUI thread.

---

### 2. `DirectConnection` vs. `QueuedConnection` vs. `AutoConnection`
| Connection type | Where does the slot execute? | Cross-thread GUI safety |
| :--- | :--- | :--- |
| `Qt::DirectConnection` | Immediately in the **emitting thread** | Unsafe if a worker emits to a `QWidget` slot |
| `Qt::QueuedConnection` | Posted as an event to the **receiver's thread** event loop | Safe when receiver lives in the GUI thread |
| `Qt::AutoConnection` (default) | Direct if **emitting thread == receiver's thread affinity**; Queued otherwise | Safe across threads (requires an active event loop on receiver's thread) |

> **Important nuance:** `Qt::AutoConnection` compares the thread *currently emitting the signal* against the *receiver's thread affinity*—not "sender affinity vs. receiver affinity."

---

### 3. `QObject` thread affinity & the `QThread` distinction
- **Thread affinity:** Which thread's event loop delivers queued signals and posted events to that `QObject`.
- **`worker->moveToThread(thread)`** changes `worker`'s thread affinity; it does **not** move memory addresses, and Qt forbids moving a `QObject` that already has a parent.
- **Controller vs. worker thread:** `QThread *thread = new QThread(this)` belongs to the thread that *created* it (e.g., GUI thread), while `thread->start()` launches a new OS thread that runs `worker`'s queued slots.

---

### 4. The `FileScanner` worker-object pattern
Create a parentless `FileScanner : public QObject`, move it onto a `QThread`, trigger `scanFiles()` on `&QThread::started`, connect `progressChanged` / `currentFileChanged` to GUI slots (queued automatically across threads), wire `scanFinished -> &QThread::quit`, and schedule `finished -> &QObject::deleteLater`.

See the runnable Core example in [examples/lesson61_thread_affinity_scanner/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/examples/lesson61_thread_affinity_scanner/main.cpp).

---

### 5. Cooperative cancellation & safe shutdown
Calling `thread->quit()` only asks the thread's event loop to exit—if a slot is currently running a long loop, `quit()` cannot interrupt it mid-loop until that slot returns to `exec()`.

- Use a `std::atomic<bool> stopRequested{false};` flag checked inside the loop (`requestStop()` sets `stopRequested.store(true)`).
- Never use `QThread::terminate()` for normal cancellation (can leave mutexes locked or objects half-updated) and never destroy a running `QThread`.
- Always ensure the receiver thread runs an event loop (`exec()`), otherwise queued signals will never be delivered.

---

### 6. Consolidated thread-safety rules
| Rule | Reason |
| :--- | :--- |
| Keep `QWidget` operations on the GUI thread | Widgets are not generally thread-safe |
| Use queued signals for worker-to-GUI updates | Executes slots safely on the receiver's event loop |
| Keep track of `QObject` thread affinity | Determines where queued events execute |
| Never move a parented `QObject` | Qt prohibits moving objects with parents across threads |
| Synchronize shared mutable data | Prevent C++ data races |
| Never block the GUI thread with long waits | Keeps UI responsive |
| Never destroy a running `QThread` | Coordinate `quit()` / completion before teardown |

---

### 7. Knowledge check
1. A worker thread emits a signal connected to a GUI widget via `Qt::QueuedConnection`. Where does the widget's slot execute?
2. What does `moveToThread()` actually change?
3. Where does a `QThread` object normally live?
4. Why can `thread->quit()` fail to stop a running worker immediately?
5. Give an example of an operation that is unsafe directly from a worker thread.

**Next up:** [Lesson 62: Qt Networking Fundamentals](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C2_Networking/reading.md) — IP addresses, DNS, ports, TCP, UDP, and network communication in `PART_C_Advanced/C2_Networking/`.

---

## 2. Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## 3. Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
