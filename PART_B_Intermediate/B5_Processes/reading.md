# B5 Processes

## 1. Learn it

---

## Lesson 52: Qt Processes with `QProcess`

How a Qt application launches external OS programs, passes arguments safely, communicates via `stdin` / `stdout` / `stderr`, handles exit codes, and runs processes asynchronously without freezing the event loop.

### 1. What is a process?
- **Program:** an executable file stored on disk (e.g., `chrome.exe`, `notepad.exe`, `SystemMonitor.exe`).
- **Process:** a running instance of that program currently scheduled and allocated memory/resources by the OS. A single executable on disk can have multiple running processes simultaneously.

### 2. Why `QProcess`?
Qt does not wrap every OS utility (like `ipconfig`, `tasklist`, `systeminfo`, or `ping`) in dedicated C++ classes. `QProcess` lets your Qt application start external programs, pass arguments, read their standard output and error streams, write to standard input, monitor state and exit codes, and stop them cleanly or forcibly.

### 3. Your first synchronous `QProcess` example (`ipconfig`)
```cpp
#include <QCoreApplication>
#include <QDebug>
#include <QProcess>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QProcess process;
    process.start("ipconfig");

    if (!process.waitForStarted()) {
        qWarning() << "Process failed to start:" << process.errorString();
        return 1;
    }

    if (!process.waitForFinished()) {
        qWarning() << "Process failed:" << process.errorString();
        return 1;
    }

    QByteArray output = process.readAllStandardOutput();
    qDebug().noquote() << output;

    return 0;
}
```

---

### 4. Standard streams: `stdin`, `stdout`, and `stderr`
| Stream | Direction | Purpose | Qt method |
| :--- | :--- | :--- | :--- |
| `stdin` | Qt → child process | Input sent to the external program | `write()`, `closeWriteChannel()` |
| `stdout` | Child process → Qt | Normal program output | `readAllStandardOutput()` |
| `stderr` | Child process → Qt | Diagnostic / error messages | `readAllStandardError()` |

> **Important:** An external program can write diagnostic text to `stderr` even when it exits normally with exit code `0`. Never assume every byte on `stderr` means failure.

---

### 5. Passing arguments safely
Always pass the executable name and its argument list separately:

```cpp
// Good: executable and arguments separated
process.start("ping", {"-n", "4", "google.com"});
```

Separating the program from its arguments avoids shell-quoting bugs and reduces command-string parsing errors.

---

### 6. Synchronous vs. asynchronous execution
| Mode | Mechanism | Effect on caller | When to use |
| :--- | :--- | :--- | :--- |
| **Synchronous** | `waitForStarted()`, `waitForFinished()` | Blocks the calling thread until completion or timeout | Simple scripts or background worker threads |
| **Asynchronous** | Signals & slots (`app.exec()`) | Returns immediately to the event loop; UI stays responsive | **Always preferred in GUI applications** |

**Key asynchronous `QProcess` signals:**
- `started()` — child process started successfully
- `readyReadStandardOutput()` — new data available on `stdout`
- `readyReadStandardError()` — new data available on `stderr`
- `finished(int exitCode, QProcess::ExitStatus status)` — child process completed
- `errorOccurred(QProcess::ProcessError error)` — startup/runtime error occurred

---

### 7. Exit codes and exit status
Inside `finished(int exitCode, QProcess::ExitStatus status)`:
- **`exitCode`:** `0` conventionally means success, while non-zero values indicate program-specific errors or statuses.
- **`QProcess::ExitStatus`:**
  - `QProcess::NormalExit` — the process exited normally (even if `exitCode != 0`).
  - `QProcess::CrashExit` — the process crashed or was forcibly killed.

---

### 8. Process states and termination
Check state with `process.state()`:
- `QProcess::NotRunning`
- `QProcess::Starting`
- `QProcess::Running`

To stop a running child process:
- `process.terminate()` — polite request asking the program to close gracefully (where supported).
- `process.kill()` — immediate forced termination (last resort).

---

### 9. Writing to `stdin`, working directories, and environment variables
Sending input to an interactive child process (e.g., Python reading `input()`):

```cpp
QProcess process;
process.start("python", {"receiver.py"});

if (process.waitForStarted()) {
    process.write("Ganesh\n");
    process.closeWriteChannel(); // Signal EOF on stdin so child stops waiting
    process.waitForFinished();
    qDebug().noquote() << process.readAllStandardOutput();
}
```

Configuring working directory and environment variables before `start()`:

```cpp
QProcess process;
process.setWorkingDirectory("C:/MyApplication");

QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
env.insert("APP_MODE", "DEBUG");
process.setProcessEnvironment(env);

process.start("python", {"script.py"});
```

---

### 10. Security: Never blindly execute user input
- Never concatenate untrusted user text into a shell command line.
- Prefer separated arguments (`process.start(program, args)`), validate executables and arguments, avoid unnecessary elevated privileges, and enforce timeouts/error handling.
- Remember that separated arguments avoid shell interpretation by default, **not** dangerous behaviors built into the invoked executable itself.

---

### 11. Mini-project: Asynchronous Network Checker (`ping`)
See [examples/lesson52_network_checker/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_B_Intermediate/B5_Processes/examples/lesson52_network_checker/main.cpp) for an asynchronous Qt 6 Core program connecting `readyReadStandardOutput`, `readyReadStandardError`, `finished`, and `errorOccurred` to run `ping -n 4 google.com` cleanly via `app.exec()`.

---

### 12. Lesson recap & knowledge check
| Concept | Purpose |
| :--- | :--- |
| `QProcess::start(prog, args)` | Launches an external process with separated arguments |
| `readAllStandardOutput()` / `Error()` | Reads `stdout` / `stderr` |
| `write()` / `closeWriteChannel()` | Sends data to `stdin` and closes input |
| `waitForFinished()` | Blocks synchronously (avoid on GUI thread) |
| `finished` / `readyRead...` signals | Event-driven asynchronous execution |
| `terminate()` / `kill()` | Polite stop request vs. forced termination |
| `setWorkingDirectory()` / `setProcessEnvironment()` | Configures child process execution context |

**Knowledge check:**
1. What is the difference between a *program* and a *process*?
2. Which Qt class launches external programs?
3. What happens if you call `waitForFinished()` on the GUI thread?
4. Which signal notifies you when new standard output arrives?
5. What is the difference between `terminate()` and `kill()`?

**Next up:** Lesson 53: `QProcess` Advanced — Process Lifecycle, Timeouts, Errors, and Multiple Processes.

---

## Lesson 53: `QProcess` Advanced (Lifecycle, Timeouts, Errors & Multiple Processes)

Moving from launching a single command to managing external processes reliably: handling states and startup failures, enforcing timeouts asynchronously, coordinating multiple concurrent processes, buffering line-based output, and encapsulating process logic inside a reusable `QObject` class.

### 1. The `QProcess` lifecycle
`QProcess` transitions through three states (`process.state()`):

```text
NotRunning ──start()──▶ Starting ──OS launches──▶ Running ──exits / killed──▶ NotRunning
```

- `QProcess::NotRunning`
- `QProcess::Starting`
- `QProcess::Running`

> **Important:** `start()` is asynchronous. Immediately after calling `start()`, the process is often still in `Starting`, not `Running` yet.

---

### 2. Understanding `QProcess` errors
Connect `QProcess::errorOccurred` to diagnose startup and runtime failures:

| Error (`QProcess::ProcessError`) | Meaning |
| :--- | :--- |
| `FailedToStart` | OS could not find or launch the executable |
| `Crashed` | Child process crashed after starting |
| `Timedout` | A blocking `waitFor*()` call timed out |
| `WriteError` | Failed writing to `stdin` |
| `ReadError` | Failed reading from `stdout` / `stderr` |
| `UnknownError` | An unknown error occurred |

Retrieve a readable explanation via `process.errorString()`.

**Distinguish two failure cases:**
- **Could not start (`FailedToStart`):** e.g., `process.start("unknown_program")` — the executable could not be launched (`finished()` will not emit).
- **Started, then failed:** the program ran and exited normally (`NormalExit`) with a non-zero exit code.

---

### 3. Timeouts: Preventing hanging processes
A continuous command like `ping -t google.com` runs indefinitely unless stopped.

- **Blocking timeout (avoid on GUI threads):** `process.waitForFinished(5000)` waits up to 5 seconds, then calls `process.kill()`.
- **Asynchronous timeout (`QTimer` + `QProcess`):** preferred for event-driven apps:

```cpp
QProcess *process = new QProcess(&app);
QTimer *timer = new QTimer(&app);
timer->setSingleShot(true);

QObject::connect(process, &QProcess::finished,
                 [process, timer](int exitCode, QProcess::ExitStatus) {
    timer->stop();
    qDebug() << "Process finished with exit code:" << exitCode;
    process->deleteLater();
    QCoreApplication::quit();
});

QObject::connect(timer, &QTimer::timeout, [process]() {
    if (process->state() != QProcess::NotRunning) {
        qWarning() << "Process timed out";
        process->kill();
    }
});

process->start("ping", {"-t", "google.com"});
timer->start(5000);
```

In production code, also stop the timer on `FailedToStart` and make sure `process->kill()` completion is handled cleanly.

---

### 4. Managing and coordinating multiple processes
Each external command gets its own `QProcess` instance with independent lifecycle and output channels. When running several commands in parallel (e.g., `ipconfig`, `tasklist`, `systeminfo`), use a shared completion counter and count **`FailedToStart` as a completed attempt** so the application never hangs waiting for a command that never launched:

```cpp
int completedCount = 0;
const int totalProcesses = 3;

auto onFinished = [&]() {
    completedCount++;
    qDebug() << "Completed:" << completedCount << "of" << totalProcesses;
    if (completedCount == totalProcesses) {
        qDebug() << "All processes completed";
        app.quit();
    }
};

QStringList commands = {"ipconfig", "tasklist", "systeminfo"};
for (const QString &command : commands) {
    QProcess *process = new QProcess(&app);

    QObject::connect(process, &QProcess::finished, &app,
                     [&, process, command](int exitCode, QProcess::ExitStatus) {
        qDebug() << command << "finished with" << exitCode;
        onFinished();
        process->deleteLater();
    });

    QObject::connect(process, &QProcess::errorOccurred, &app,
                     [&, process, command](QProcess::ProcessError error) {
        qWarning() << "Process error:" << command << error;
        if (error == QProcess::FailedToStart) {
            onFinished();
            process->deleteLater();
        }
    });

    process->start(command);
}
```

> **Production tip:** Attach a per-process completion guard (flag) so each process increments the counter at most once regardless of which signals arrive.

---

### 5. Process channel modes
Configure how `stdout` and `stderr` are routed using `setProcessChannelMode()`:
- `QProcess::SeparateChannels` — default; read `stdout` and `stderr` separately.
- `QProcess::MergedChannels` — combines `stdout` and `stderr` into `readAllStandardOutput()` (handy for unified console output).
- `QProcess::ForwardedChannels` — forwards both channels to the parent application's console.
- `QProcess::ForwardedOutputChannel` / `QProcess::ForwardedErrorChannel` — forwards one channel only.

---

### 6. Output buffering for line-based parsing
`readyReadStandardOutput()` emits whenever chunks arrive, which may split lines across multiple signals (`"Check"` then `"ing..."`). Accumulate into a `QByteArray` buffer and extract complete lines:

```cpp
QByteArray buffer;

QObject::connect(&process, &QProcess::readyReadStandardOutput, [&]() {
    buffer += process.readAllStandardOutput();

    while (buffer.contains('\n')) {
        int position = buffer.indexOf('\n');
        QByteArray line = buffer.left(position);
        buffer.remove(0, position + 1);
        qDebug().noquote() << line;
    }
});
```

Remember to flush any trailing bytes remaining in `buffer` when `finished()` fires.

---

### 7. Encapsulating `QProcess` in a reusable `ProcessManager` class
Instead of scattering `QProcess` wiring across application features, wrap lifecycle, error forwarding, and signals inside a `QObject` manager (`ProcessManager` exposing `outputReceived`, `processFinished`, and `processError`).

See the complete runnable project in [examples/lesson53_process_manager/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_B_Intermediate/B5_Processes/examples/lesson53_process_manager/main.cpp).

---

### 8. `QProcess` vs. `QThread`
| `QProcess` | `QThread` |
| :--- | :--- |
| Starts an external OS executable | Runs C++ code in another thread inside your app |
| Separate process memory space | Shares process memory with other threads |
| Communicates over `stdin`/`stdout`/`stderr` | Communicates via shared objects / signals & slots |
| Best for launching CLI tools (`ping`, `python`) | Best for parallel or long C++ computations |

> **Clarification:** `QProcess`'s asynchronous signals do **not** mean Qt spawned an application worker thread for your code—the event loop multiplexes process notifications on the calling thread.

---

### 9. Lesson recap & knowledge check
1. What does `QProcess::FailedToStart` mean?
2. Why should a GUI application avoid `waitForFinished()` for long-running processes?
3. What is the purpose of `QProcess::MergedChannels`?
4. Why should we buffer process output across `readyReadStandardOutput()` signals?
5. Which is more appropriate for launching an external executable (`QThread`, `QProcess`, `QTimer`)?

**Next up:** [Lesson 54: Qt Concurrent — Running Background Tasks Without Managing Threads Manually](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_C_Advanced/C1_Concurrency_and_Threading/reading.md) (`QtConcurrent::run()`, `QFuture`, and `QFutureWatcher` in `PART_C_Advanced/C1_Concurrency_and_Threading/`).

---

## 2. Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## 3. Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
