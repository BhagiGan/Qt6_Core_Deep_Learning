# Course map

## Part A — Beginners (15h 42m; 16 sections; 149 lectures)
| Phase | Course topics | Purpose |
|---|---|---|
| A1 | Introduction, Qt, installation, Qt Creator | Understand the problem Qt solves and the development environment |
| A2 | Intro to C++, first steps, variables/constants, input/output, flow control | Understand how a C++ program stores information and makes decisions |
| A3 | Functions, scope, pointers | Understand reusable behavior, lifetime and memory addresses |
| A4 | Classes, signals and slots | Model objects and communication |
| A5 | Casting, exception handling, templates | Make conversions, failures and reusable code safer |
| A6 | QString, QVariant, QList, QVector, QMap, QTimer, logging, properties, getters/setters | Use foundational Qt Core types |

**Mini lab:** console toolkit using QString, containers, QTimer and logging.

## Part B — Intermediate (11h 8m; 16 sections; 128 lectures)
| Phase | Grouped topic sequence | Source-listed coverage |
|---|---|---|
| B1 | QObject and Qt object world | QObject, QObject macros, signals/slots, disable copy |
| B2 | Memory and ownership | Stack/heap, leaks, dangling pointers, smart pointers, parent/child, scoped/shared pointers |
| B3 | Containers and views | Lists, vectors, sets, maps, sorting/filling containers, views |
| B4 | Files, settings and data representation | Settings/groups, folders/files/navigation, read/write, storage/file info, QDebug/logging, ASCII, UTF-8/UTF-16, Base64/Hex, compression, custom macros, typedef |
| B5 | Processes and asynchronous work | Processes, communication, exit codes/lifecycle, async vs thread, basic threading, thread pools, concurrency and memory management |

The source PDF's preview does not expose every intermediate section heading. This grouping follows its stated learning outcomes and does not claim to reproduce hidden section titles.

## Part C — Advanced (13h 3m; 8 sections; 131 lectures)
| Phase | Topic | Source-listed coverage |
|---|---|---|
| C1 | Threading and concurrency | Synchronous/asynchronous/threaded coding, synchronization, Qt Concurrent, futures, thread pools, semaphores, mutexes |
| C2 | Networking | Networking concepts, host addresses, proxies, TCP/UDP sockets, SSL/SSL sockets, QNetworkAccessManager |
| C3 | Libraries and plugins | Create/load libraries, static/shared libraries, plugins, dependency trees, plugin loader |
| C4 | Databases | Database concepts, drivers, connections and operations |
| C5 | Testing and deployment | Unit/data-driven tests, failure handling, deployment concepts, Windows/macOS/Linux |

## Deliberate revisits
- Pointers: A3 first look → B2 lifetime and ownership.
- Signals/slots: A4 first look → B1 QObject context.
- QList/QVector/QMap: A6 first look → B3 broader container selection.
- qDebug family: A6 first look → B4 logging.
- Threads: B5 introduction → C1 synchronization and Qt Concurrent.

## Project progression
V0 Console toolkit → V1 GUI → V2 data ownership → V3 files/settings/logs → V4 background work → V5 networking → V6 plugins → V7 database → V8 tests and deployment.

## Study rhythm
Use 25-minute blocks. A block is one concept, one small example, and one recall/application checkpoint. The video is a supporting resource, not the finish line.
