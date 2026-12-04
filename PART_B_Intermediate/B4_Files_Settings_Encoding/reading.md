# B4 Files Settings Encoding

## Lesson 43: Qt Logging and Debugging — `qDebug()`, `qInfo()`, `qWarning()`, `qCritical()`, `qFatal()` and Logging Categories

*(Continuing from [B1 — Lesson 42: Qt Events Deep Dive](../../PART_B_Intermediate/B1_QObject/reading.md#lesson-42-qt-events-deep-dive--qevent-mousekeyboard-events-event-filters-and-custom-events))*

### 1. The problem: Applications need a diagnostic record
When a failure happens on a user's machine and you weren't attached with a debugger, plain `std::cout` lacks severity levels, module filtering, source context, and file persistence. Qt provides a structured logging framework.

### 2. Qt's five main logging functions

| Function | Purpose | Severity |
|---|---|---|
| `qDebug()` | Development / internal diagnostics | Low |
| `qInfo()` | Normal application lifecycle events | Low |
| `qWarning()` | Unexpected condition; app can usually continue | Medium |
| `qCritical()` | Serious error (does **not** terminate by itself) | High |
| `qFatal()` | Unrecoverable failure; logs and terminates (`abort()`) | Highest |

All five support stream-style formatting for Qt and C++ types (`qDebug() << "CPU:" << cpuUsage;`). Use `qFatal(...)` only when the app truly cannot continue safely.

### 3. Severity levels in context
- `qDebug()` → *"Timer triggered; reading CPU"*
- `qInfo()` → *"System Monitor started; settings saved"*
- `qWarning()` → *"Config file missing; using defaults"*
- `qCritical()` → *"Failed to initialize monitoring service"*
- `qFatal()` → *"Unable to initialize essential app resources"*

### 4. Why structured logging beats printing everything
Logging every step at `qDebug()` in a 1-second loop floods output. You need per-module categories and runtime filter rules so development builds stay verbose while production builds emphasize warnings and errors.

### 5. Logging categories (`QLoggingCategory`)
Define named categories per subsystem:

```cpp
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(logCpu, "app.cpu")
Q_LOGGING_CATEGORY(logMemory, "app.memory")
```

| Default function | Category version |
|---|---|
| `qDebug()` | `qCDebug(category)` |
| `qInfo()` | `qCInfo(category)` |
| `qWarning()` | `qCWarning(category)` |
| `qCritical()` | `qCCritical(category)` |

### 6. Category logging example
See [lesson43_logging_categories/](examples/lesson43_logging_categories/).

### 7. Filtering with logging rules
Filter categories in code or via the `QT_LOGGING_RULES` environment variable:

```cpp
QLoggingCategory::setFilterRules(
    "app.cpu.debug=false\n"
    "app.memory.warning=true"
);
```

Or in Windows Command Prompt before running:
```bat
set QT_LOGGING_RULES=app.cpu.debug=false
```

*(Note: `qFatal()` messages are not suppressed like ordinary debug logs via category filter rules.)*

### 8. Writing logs to a file (`qInstallMessageHandler()`)
See [lesson43_file_logger/](examples/lesson43_file_logger/) for writing timestamped, severity-tagged logs with `QMessageLogContext` (`context.file`, `context.line`) to `application.log`.

**Production notes:**
- Installing a custom handler **replaces** Qt's default handler (explicitly forward to stderr/console if you still want console output).
- Keep the log file open, protect writes across threads (mutex), rotate log files, and avoid logging secrets.
- Qt automatically calls `abort()` after invoking the handler on `QtFatalMsg`, so an explicit `abort()` inside the handler isn't necessary in a typical setup.

### 9. Logging vs. debugging
- **Logging** records what happened at runtime (`[WARNING] CPU reading unavailable`).
- **Debugging** investigates why it happened using breakpoints, call stacks, variable inspection, and stepping.

### 10. System Monitor logging architecture
Organize categories cleanly across modules:
- `app.cpu` (`logCpu`)
- `app.memory` (`logMemory`)
- `app.network` (`logNetwork`)
- `app.config` (`logConfig`)

### 11. Knowledge check
1. Which Qt logging function terminates the application?
2. What is the main purpose of `QLoggingCategory`?
3. Which function installs a custom Qt message handler?
4. What is the difference between logging and debugging?

### 12. Lesson recap
- Use `qDebug`/`qInfo`/`qWarning`/`qCritical`/`qFatal` according to severity.
- Group module logs with `Q_LOGGING_CATEGORY` and filter them via `setFilterRules()` or `QT_LOGGING_RULES`.
- Persist logs to disk via `qInstallMessageHandler()`.

**Next up:** Lesson 44: Qt Properties and Object Introspection in Practice — connecting `Q_PROPERTY`, `QMetaObject`, and `QMetaProperty` to real app settings and monitoring components (connects to [B1 — QObject](../B1_QObject/reading.md)).

---

## Lesson 48: Qt File Handling — `QFile`, `QIODevice`, `QTextStream` & `QSaveFile`

*(Continuing from [B2 — Lesson 47: Qt Object Ownership vs. Smart Pointer Ownership](../B2_Memory_and_Ownership/reading.md#lesson-47-qt-object-ownership-vs-smart-pointer-ownership))*

### 1. The problem: RAM is temporary
Variables in RAM disappear when the process exits. Persistent storage writes data to disk via the operating system's filesystem.

### 2. `QFile` — representing a file
`QFile file("report.txt");` creates a C++ handle object—it does **not** open or create the file on disk until you call `file.open(...)`.

### 3. `QIODevice` — the common I/O abstraction
`QIODevice` is the base interface shared across Qt I/O classes (`QFile` for disk files, `QBuffer` for memory, `QTcpSocket` for TCP, `QSerialPort` for serial), giving them uniform `open()`, `read()`, `write()`, `readAll()`, and `close()` operations.

### 4. Opening modes (`QIODevice::OpenMode`)

| Mode | Meaning |
|---|---|
| `QIODevice::ReadOnly` | Read data |
| `QIODevice::WriteOnly` | Write data (creates if missing; **truncates** existing unless combined with `Append`) |
| `QIODevice::ReadWrite` | Read and write |
| `QIODevice::Append` | Append new writes to the end without erasing existing contents |
| `QIODevice::Truncate` | Clear existing contents when opening |
| `QIODevice::Text` | Text-mode newline translation where applicable |

Combine flags with `|`: `file.open(QIODevice::WriteOnly | QIODevice::Text)`.

### 5. Working directory & error handling
- Relative paths like `"system_report.txt"` resolve relative to `QDir::currentPath()` (often `build/Debug/`), **not** necessarily the source folder.
- Always check `open()` and inspect `file.errorString()` on failure.

### 6. `QByteArray` vs. `QString` and `QTextStream`
- **`QByteArray`:** raw bytes (binary data, network payloads, raw file contents via `file.readAll()`).
- **`QString`:** Unicode text.
- **`QTextStream`:** formatted text I/O over a `QIODevice` (`stream << "CPU: " << 45.7 << "%\n";`).
- For huge log/CSV files, read incrementally with `while (!stream.atEnd()) { QString line = stream.readLine(); }` instead of `readAll()`.

### 7. Safe file replacement with `QSaveFile`
Overwriting an existing config file directly with `QFile` (`WriteOnly`) truncates the original—if the app crashes mid-write, the file can be left half-written and corrupted.

`QSaveFile` writes to a temporary file and atomically replaces the target only when you call **`file.commit()`**:

```cpp
QSaveFile file("settings.txt");
if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    return 1;
}
QTextStream stream(&file);
stream << "theme=dark\n";
if (!file.commit()) {
    qDebug() << "Saving failed:" << file.errorString();
}
```

If an error occurs before `commit()`, the original file stays intact.

### 8. `QFileInfo`, `QDir`, and `QStandardPaths`

| Class | Responsibility |
|---|---|
| `QFile` | Open, read, write, append files |
| `QTextStream` | Convenient formatted text I/O |
| `QSaveFile` | Safer replacement of important files via `commit()` |
| `QFileInfo` | Inspect metadata (`exists()`, `size()`, `suffix()`, `lastModified()`, `absoluteFilePath()`) |
| `QDir` | Create/check directories (`mkpath()`, `exists()`, `entryList()`) |
| `QStandardPaths` | Locate OS-appropriate directories (`QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)`) instead of hardcoding user paths |

### 9. System Monitor storage layout
Separate files by lifecycle and purpose: `settings.ini` (app config), `monitor.log` (diagnostic log), `history.csv` (app data), and user-exported `report.txt` (user-chosen path).

### 10. Mini-project — Qt file utility
See [lesson48_file_utility/](examples/lesson48_file_utility/) creating `SystemMonitorData/`, writing `report.txt` safely with `QSaveFile`, appending `monitor.log` with `QFile`, reading back line-by-line with `QTextStream`, and inspecting metadata with `QFileInfo`.

### 11. Common mistakes to avoid
1. Calling `write()` without checking the `bool` return value of `open()`.
2. Opening an existing log with `WriteOnly` alone (truncates previous entries) instead of `WriteOnly | Append`.
3. Assuming relative paths point to the source directory rather than `QDir::currentPath()`.
4. Using plain `QFile` overwrite instead of `QSaveFile` + `commit()` for critical settings/data files.
5. Ignoring `commit()` failure.

### 12. Knowledge check
1. What is the purpose of `QIODevice`?
2. What happens when you open an existing file with `QIODevice::WriteOnly` without `Append`?
3. Which mode preserves previous log entries while adding new ones?
4. Why use `QTextStream` over raw `QFile::write()` for text reports?
5. What is the main advantage of `QSaveFile` (`commit()`)?
6. What does `QFileInfo` inspect?

### 13. Lesson recap
RAM data → `QByteArray` / `QTextStream` → `QIODevice` (`QFile` / `QSaveFile`) → OS filesystem → Disk (`QDir` / `QStandardPaths` / `QFileInfo` for organization and metadata).

**Next up:** Lesson 49: Qt Settings & Configuration — `QSettings`, INI files, groups, defaults, and remembering window geometry & user preferences.

---

## Lesson 49: Qt Settings & Configuration — `QSettings`, INI Files, and Persistent Preferences

### 1. The problem: Preferences stored only in RAM reset on restart
Themes, refresh intervals, window sizes, and toggle flags disappear when the app exits unless persisted. Writing custom `QFile` parsers for every key-value preference is boilerplate—Qt solves this with **`QSettings`**.

### 2. What is `QSettings`?
`QSettings` is a persistent key-value storage API supporting native platform backends (Windows Registry) and portable `.ini` files.

### 3. Basic usage & `QVariant` integration
```cpp
QSettings settings("MyCompany", "SystemMonitor");
settings.setValue("theme", "dark");

QString theme = settings.value("theme").toString();
```
Because preferences span strings, `int`, `bool`, and `double`, `QSettings::value()` returns a `QVariant` that converts to the target type (`.toInt()`, `.toBool()`, `.toDouble()`, `.toString()`).

### 4. Always supply default values
For first-time installs where a key is absent, pass a fallback as the second argument:

```cpp
QString theme = settings.value("theme", "dark").toString();
int refreshRate = settings.value("refreshRate", 1000).toInt();
bool showCPU = settings.value("showCPU", true).toBool();
```

### 5. Organizing settings with groups
Use `beginGroup()` / `endGroup()` (always balanced!) or slash-separated keys (`"Appearance/theme"`):

```cpp
settings.beginGroup("Appearance");
settings.setValue("theme", "dark");
settings.setValue("opacity", 0.9);
settings.endGroup();
```

### 6. Native Windows Registry vs. INI files
- **Default (`QSettings("MyCompany", "SystemMonitor")`):** Uses `QSettings::NativeFormat` (Windows Registry under `HKEY_CURRENT_USER\Software\MyCompany\SystemMonitor`).
- **Portable INI file (`QSettings("settings.ini", QSettings::IniFormat)`):** Human-readable `[Appearance]` / `[Monitoring]` text file easy to inspect or ship.

### 7. `sync()`, `status()`, `contains()`, `remove()`, and `clear()`
- Qt persists changes automatically, or you can flush explicitly with `settings.sync()` and check `settings.status() != QSettings::NoError`.
- Check existence with `settings.contains("Appearance/theme")`.
- Reset specific groups/keys with `settings.remove("Monitoring")` (be careful with `settings.clear()`, which wipes **all** keys in that `QSettings` scope).

### 8. Remembering window geometry & dock/toolbar state
```cpp
// In MainWindow constructor (set sensible default size first!)
resize(1000, 700);
QSettings settings("MyCompany", "SystemMonitor");
if (settings.contains("Window/geometry")) {
    restoreGeometry(settings.value("Window/geometry").toByteArray());
}
restoreState(settings.value("Window/state").toByteArray());

// In MainWindow::closeEvent(QCloseEvent *event)
settings.setValue("Window/geometry", saveGeometry());
settings.setValue("Window/state", saveState());
QMainWindow::closeEvent(event);
```
- `saveGeometry()` / `restoreGeometry()` → window size & screen position.
- `saveState()` / `restoreState()` → `QMainWindow` toolbar & dock-widget layout.

### 9. Reusable `SettingsManager` pattern
See [lesson49_qsettings_manager/](examples/lesson49_qsettings_manager/) (`SettingsManager.h`, `SettingsManager.cpp`, `main.cpp`) centralizing keys and defaults instead of scattering raw `QSettings` strings across every class.

### 10. Settings vs. application data vs. secrets

| Data kind | Recommended storage |
|---|---|
| Theme, refresh rate, window geometry | `QSettings` |
| CPU history, large datasets | File or database |
| Log entries, user reports | Log / export files |
| API credentials / secrets | Secure OS credential store (not plain `QSettings`) |

### 11. Practice exercise
Starter folder: [lesson49_qsettings_practice/](exercises/lesson49_qsettings_practice/)

1. Save `theme = "dark"`, `refreshRate = 2000`, and `showCPU = true`, then close the app.
2. Modify `main.cpp` to read those keys back on the next run and verify they survived restart.
3. Experiment with removing `theme`, testing the `"dark"` fallback default, and calling `clear()`.

### 12. Knowledge check
1. What problem does `QSettings` solve?
2. What does `settings.value("theme", "dark")` return if `"theme"` is not yet saved?
3. What does `beginGroup("Monitoring")` do (and why must `endGroup()` match it)?
4. Which backend does the two-argument `QSettings(org, app)` constructor use by default on Windows?
5. What is the difference between `saveGeometry()` and `saveState()`?
6. Should millions of CPU history samples be stored as `QSettings` keys?

### 13. Lesson recap
`QSettings` provides persistent key-value storage (`NativeFormat` or `IniFormat`) backed by `QVariant`, groups, default fallbacks, and `QMainWindow` geometry/state helpers.

**Next up:** Lesson 50: Qt File System Deep Dive — `QFile`, `QDir`, `QFileInfo`, copying/moving/renaming, permissions, and recursive directory traversal.

---

## Lesson 50: Qt File System Deep Dive (`QFile`, `QDir`, `QFileInfo`, `QDirIterator`, `QStandardPaths`)

How a Qt desktop application manages entire directories, inspects file metadata, resolves OS-standard paths, traverses directory trees recursively, and controls permissions.

### 1. The real-world problem: Managing folders and files
A System Monitor application generates log files, saves reports, loads configuration files, and lets users export or delete old data:

```text
SystemMonitor/
├── config.ini
├── logs/
│   ├── app.log
│   ├── error.log
│   └── network.log
└── reports/
    ├── report_01.txt
    └── report_02.txt
```

To inspect `.log` files, display file sizes and modification timestamps, create folders, copy/move/delete reports, and search nested directories reliably across Windows, Linux, and macOS, Qt separates responsibilities across three core classes:

| Class | Responsibility | Mental model |
| :--- | :--- | :--- |
| `QFile` | File contents and operations (open, read, write, copy, rename, remove) | The file itself (worker) |
| `QDir` | Folder navigation, creation, listing, filtering, deletion | The folder (container) |
| `QFileInfo` | Metadata (size, extension, timestamps, permissions, paths) | The file's ID card |

---

### 2. File operations with `QFile`
Beyond reading and writing contents, `QFile` provides static helpers for common file management tasks:

```cpp
// Check existence
if (QFile::exists("config.ini")) {
    qDebug() << "Configuration file found.";
}

// Copy (fails if the destination file already exists!)
bool copied = QFile::copy("logs/app.log", "logs/app_backup.log");
if (!copied) {
    qWarning() << "Failed to copy file (destination may already exist).";
}

// Rename or move (moving across directories works too)
QFile::rename("logs/app_backup.log", "reports/app_backup.log");

// Remove (deletes permanently — does NOT send to Recycle Bin / Trash)
QFile::remove("reports/app_backup.log");
```

- Always check `QFile::exists(dest)` or remove the old destination explicitly before calling `QFile::copy()`, because `QFile::copy()` refuses to overwrite an existing file.
- `QFile::remove()` permanently deletes the file without moving it to the system Trash/Recycle Bin.

---

### 3. Working with directories using `QDir`
Create a `QDir` object representing a folder path (`QDir dir("SystemMonitor/logs");`):

```cpp
QDir dir("SystemMonitor/logs");
if (!dir.exists()) {
    qDebug() << "Logs folder does not exist.";
}

// Create a single directory level (fails if parent folders don't exist)
dir.mkdir("archive");

// Create full directory hierarchies recursively (safe even if folders already exist)
QDir().mkpath("SystemMonitor/reports/2026/march");

// List filtered files in the directory
QDir logsDir("SystemMonitor/logs");
QStringList logFiles = logsDir.entryList({"*.log"}, QDir::Files);
for (const QString &file : logFiles) {
    qDebug() << "Found log:" << file;
}

// Remove an empty directory
logsDir.rmdir("archive");

// Remove a directory AND all of its contents recursively (use with extreme caution!)
QDir tempDir("SystemMonitor/temp");
tempDir.removeRecursively();
```

Wildcard filters in `entryList()` support `*` (matches zero or more characters) and `?` (matches a single character), e.g., `{"*.log", "*.txt"}`.

---

### 4. Inspecting file metadata with `QFileInfo`
`QFileInfo` inspects a file or directory without opening its contents:

```cpp
QFileInfo info("SystemMonitor/logs/app.log");

qDebug() << "File name:"     << info.fileName();       // app.log
qDebug() << "Base name:"     << info.baseName();       // app
qDebug() << "Suffix:"        << info.suffix();         // log
qDebug() << "Size (bytes):"  << info.size();
qDebug() << "Is file:"       << info.isFile();
qDebug() << "Is dir:"        << info.isDir();
qDebug() << "Last modified:" << info.lastModified();
qDebug() << "Absolute path:" << info.absoluteFilePath();
```

- Use `baseName()` / `suffix()` for normal extensions (`archive.tar.gz` → `baseName()` is `archive`, `suffix()` is `gz`, whereas `completeSuffix()` is `tar.gz`).
- `absoluteFilePath()` resolves relative paths without following symlinks, whereas `canonicalFilePath()` resolves symlinks and requires the path to exist on disk.

---

### 5. Relative paths, absolute paths, and `QStandardPaths`
Relative paths like `"logs/app.log"` depend on the current working directory (`QDir::currentPath()`), which varies depending on how the user launches the application (IDE, terminal, shortcut, or file explorer).

Build safe paths using `QDir::absoluteFilePath()` or ask the operating system for standard locations via `QStandardPaths`:

```cpp
QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
QDir().mkpath(dataDir); // QStandardPaths returns the path string; it does NOT create the folder
QString logFilePath = QDir(dataDir).filePath("system_monitor.log");
```

Common `QStandardPaths` locations:
- `QStandardPaths::AppDataLocation` — persistent application data
- `QStandardPaths::AppConfigLocation` — application configuration files
- `QStandardPaths::DocumentsLocation` — user Documents folder
- `QStandardPaths::DesktopLocation` — user Desktop
- `QStandardPaths::TempLocation` — temporary files

---

### 6. Recursive traversal with `QDirIterator`
`QDir::entryList()` only scans a single directory level. To walk nested subfolders lazily and efficiently (even across large directory trees), use `QDirIterator`:

```cpp
QDirIterator it("SystemMonitor", {"*.log"}, QDir::Files, QDirIterator::Subdirectories);
while (it.hasNext()) {
    QString filePath = it.next();
    QFileInfo info(filePath);
    qDebug() << info.fileName() << "-" << info.size() << "bytes";
}
```

---

### 7. Putting it together: Log Directory Inspector
See the runnable example in [examples/lesson50_filesystem_inspector/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_B_Intermediate/B4_Files_Settings_Encoding/examples/lesson50_filesystem_inspector/main.cpp):
- Ensures the `logs/` directory exists with `mkpath()`,
- Creates sample `.log` files if missing,
- Iterates through all `.log` files using `QDirIterator`,
- Displays file names, sizes, modification times, and total log storage used.

---

### 8. File permissions
`QFile` and `QFileInfo` can read and modify file permissions (most noticeably on Linux/macOS; Windows enforces ACLs differently, so permission flags map more coarsely there):

```cpp
QFile file("logs/system.log");
QFile::Permissions perms = file.permissions();

if (perms & QFileDevice::WriteOwner) {
    qDebug() << "Owner has write permission.";
}

// Restrict file to owner read/write
file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
```

---

### 9. Lesson summary
| Task | Tool |
| :--- | :--- |
| Check file exists | `QFile::exists()` |
| Copy / move / delete file | `QFile::copy()`, `rename()`, `remove()` |
| Create directory hierarchy | `QDir::mkpath()` |
| List directory contents | `QDir::entryList()` |
| Recursive folder deletion | `QDir::removeRecursively()` |
| Inspect metadata | `QFileInfo` |
| Standard OS directories | `QStandardPaths` |
| Recursive directory search | `QDirIterator` |

### 10. Knowledge check
1. What is the difference between `QFile`, `QDir`, and `QFileInfo`?
2. Why might `QFile::copy("a.txt", "b.txt")` fail even when `a.txt` exists?
3. What is the difference between `QDir::mkdir()` and `QDir::mkpath()`?
4. Why should you prefer `QStandardPaths` instead of hardcoded paths like `"C:/MyApp/logs"`?
5. When should you use `QDirIterator` instead of `QDir::entryList()`?

**Next up:** Lesson 51: Advanced Qt File System — filters, sorting, safe file management, permissions, and directory monitoring (`QFileSystemWatcher`).

---

## Lesson 51: Advanced Qt File System (Filters, Sorting, Safe File Management & `QFileSystemWatcher`)

Managing large directories cleanly: combining `QDir` filters and sort flags, checking file sizes with `qint64`, deleting old files safely with path validation, inspecting permissions, and monitoring live directory changes.

### 1. `QDir` filters — Selecting what you need
In addition to name wildcard filters like `{"*.log"}`, `QDir` filters control which filesystem entry types and attributes appear:

| Filter | Meaning |
| :--- | :--- |
| `QDir::Files` | Files |
| `QDir::Dirs` | Directories |
| `QDir::AllEntries` | Files and directories |
| `QDir::Hidden` | Hidden entries |
| `QDir::NoDotAndDotDot` | Exclude `.` and `..` |
| `QDir::Readable` | Readable entries |
| `QDir::Writable` | Writable entries |
| `QDir::Executable` | Executable entries |

Combine flags using bitwise OR (`|`):

```cpp
QDir dir("logs");
dir.setFilter(QDir::Files | QDir::Readable | QDir::NoDotAndDotDot);

QStringList files = dir.entryList({"*.log"});
for (const QString &file : files) {
    qDebug() << file;
}
```

---

### 2. Sorting directory entries
**Filter** controls *which* entries are included; **sorting** controls *the order* they appear in:

```cpp
QDir dir("logs");

// Sort alphabetically by name
QStringList byName = dir.entryList({"*.log"}, QDir::Files, QDir::Name);

// Sort by modification time
QStringList byTime = dir.entryList({"*.log"}, QDir::Files, QDir::Time);

// Reverse the chosen sort order
QStringList byTimeReversed = dir.entryList(
    {"*.log"},
    QDir::Files,
    QDir::Time | QDir::Reversed
);
```

> **Note:** `QDir::Time` and `QDir::Reversed` are sorting flags (`QDir::SortFlags`), not entry filters (`QDir::Filters`).

---

### 3. Finding large files with `entryInfoList()` and `qint64`
Use `dir.entryInfoList()` when you need `QFileInfo` metadata (sizes, timestamps) without reopening every entry:

```cpp
QDir dir("logs");
QFileInfoList files = dir.entryInfoList({"*.log"}, QDir::Files);

const qint64 limit = 10LL * 1024 * 1024; // 10 MiB = 10 * 1024 * 1024 bytes

for (const QFileInfo &info : files) {
    if (info.size() > limit) {
        qDebug() << "Large file:" << info.fileName() << "| Size:" << info.size();
    }
}
```

Qt uses `qint64` for file sizes because files commonly exceed 32-bit `int` limits (~2 GB).

---

### 4. Safe deletion & path validation
Calling `QDir("logs").removeRecursively()` when you only meant to prune old logs wipes out the entire folder and everything inside it.

**Safer pattern:**
1. Enumerate matching individual files (`entryInfoList` or `QDirIterator` for recursive cleanup).
2. Inspect `lastModified()` against a cutoff `QDateTime`.
3. Remove only matching files and log any failures.

```cpp
QDir dir("logs");
QFileInfoList files = dir.entryInfoList({"*.log"}, QDir::Files);
QDateTime cutoff = QDateTime::currentDateTime().addDays(-30);

for (const QFileInfo &info : files) {
    if (info.lastModified() < cutoff) {
        QString path = info.absoluteFilePath();
        if (QFile::remove(path)) {
            qDebug() << "Deleted:" << info.fileName();
        } else {
            qWarning() << "Failed to delete:" << path;
        }
    }
}
```

**Security checklist for cleanup paths:**
- Keep destructive operations inside a known application-owned directory.
- Resolve and validate canonical paths (`canonicalFilePath()`) where possible.
- Check directory boundaries properly, **not** naive string prefixes (`"C:/app/logs_backup"` starts with `"C:/app/logs"`, even though it is a sibling folder!).
- Watch out for symbolic links and avoid `removeRecursively()` unless truly deleting a whole subtree.

---

### 5. `QFile` / `QFileInfo` permission flags
| Permission | Meaning |
| :--- | :--- |
| `ReadOwner` / `WriteOwner` / `ExeOwner` | Owner read / write / execute |
| `ReadUser` / `WriteUser` / `ExeUser` | Current user read / write / execute |
| `ReadGroup` / `WriteGroup` / `ExeGroup` | Group read / write / execute |
| `ReadOther` / `WriteOther` / `ExeOther` | Others read / write / execute |

```cpp
QFile::Permissions permissions = QFile::permissions("config.ini");
if (permissions & QFileDevice::WriteOwner) {
    qDebug() << "Owner has write permission";
}

QFile::setPermissions("config.ini", QFileDevice::ReadOwner | QFileDevice::WriteOwner);
```

> **Caution:** Windows ACLs and inherited permissions differ from POSIX permission bits; Qt's portable flags are useful hints/settings, not a substitute for OS security policies.

---

### 6. Recursive filtering pattern (`QDirIterator` + `QFileInfo`)
Combine `QDirIterator` (discovery across nested folders) with `QFileInfo` (size/date inspection):

```cpp
QDirIterator it("logs", {"*.log"}, QDir::Files, QDirIterator::Subdirectories);
const qint64 limit = 5LL * 1024 * 1024;

while (it.hasNext()) {
    QFileInfo info(it.next());
    if (info.size() > limit) {
        qDebug() << "Large log:" << info.absoluteFilePath() << "| Size:" << info.size();
    }
}
```

---

### 7. Directory monitoring with `QFileSystemWatcher`
`QFileSystemWatcher` monitors files and directories and emits signals (`directoryChanged`, `fileChanged`) through the Qt event loop:

```cpp
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileSystemWatcher>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QDir().mkpath("logs");

    QFileSystemWatcher watcher;
    watcher.addPath("logs");

    QObject::connect(&watcher, &QFileSystemWatcher::directoryChanged,
                     [](const QString &path) {
        qDebug() << "Directory changed:" << path;
    });

    return app.exec(); // Event loop required to deliver watcher signals
}
```

**Important limitations:**
- Behavior is platform-dependent, and rapid bursts of changes may be coalesced into a single signal.
- Watches can be dropped if a watched directory is deleted/replaced or a watched file is renamed/removed.
- Treat notifications as a trigger to **re-scan/refresh** directory state rather than an exact log of individual operations.

---

### 8. Mini-project: Advanced Log Manager
See [examples/lesson51_advanced_log_manager/](file:///c:/Users/bhagi/OneDrive/Desktop/nstl/Qt6_Core_Deep_Learning/PART_B_Intermediate/B4_Files_Settings_Encoding/examples/lesson51_advanced_log_manager/main.cpp) for a runnable Qt 6 Core program that:
- Creates `SystemMonitor/logs`,
- Recursively scans `*.log` files via `QDirIterator`,
- Displays names, absolute paths, byte sizes, and modification timestamps,
- Flags files larger than 5 MiB without auto-deleting anything.

---

### 9. Lesson summary
| Requirement | Qt API |
| :--- | :--- |
| Filter file names | `QDir::entryList()` |
| Retrieve file metadata | `QDir::entryInfoList()` |
| Sort directory entries | `QDir::Time`, `QDir::Name`, `QDir::Reversed` |
| Find large files | `QFileInfo::size()` (`qint64`) |
| Find old files | `QFileInfo::lastModified()` |
| Search nested directories | `QDirIterator` |
| Set file permissions | `QFile::setPermissions()` |
| Monitor directory changes | `QFileSystemWatcher` |
| Create directory structures | `QDir::mkpath()` |

### 10. Knowledge check
1. You want files sorted by modification time. Which sorting flag is appropriate (`QDir::Files`, `QDir::Time`, `QDir::Hidden`)?
2. You want to monitor a directory for changes. Which Qt class should you use (`QFileInfo`, `QFileSystemWatcher`, `QTextStream`)?
3. You want to find files larger than 5 MB. Which method provides the size (`QFileInfo::size()`, `QDir::mkpath()`, `QFile::rename()`)?
4. Why is `removeRecursively()` dangerous?
5. Why should you refresh directory contents after a `QFileSystemWatcher` notification?

**Next up:** Lesson 52: Qt Processes with `QProcess` — launching external programs, passing arguments, capturing stdout/stderr, and handling process errors.

---

## Connect it
