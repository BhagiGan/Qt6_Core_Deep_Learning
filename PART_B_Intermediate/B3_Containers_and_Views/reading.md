# B3 Containers and Views

## Lesson 39: Qt Containers — Managing Collections of Data

*(Continuing from [A6 — Lesson 38: `QVariant` & `QMetaType`](../../PART_A_Beginners/A6_Basic_Qt_Classes/reading.md#lesson-38-qvariant--qmetatype--how-qt-handles-unknown-data-types))*

### 1. The problem: Individual variables don't scale
Tracking 1,000 CPU readings, 500 log entries, or 100 running processes requires collections that support adding, removing, searching, sorting, and iterating cleanly.

### 2. Qt container overview

| Container | Purpose |
|---|---|
| `QList<T>` | Sequence of values (`QVector<T>` is an alias in Qt 6) |
| `QStringList` | Sequence of `QString` values with string helpers |
| `QMap<K, V>` | Key-value pairs in **sorted key order** |
| `QHash<K, V>` | Key-value pairs using hash-table lookup |
| `QSet<T>` | Unique values and set algebra |
| `QQueue<T>` / `QStack<T>` | FIFO / LIFO containers |

### 3. `QList<T>` — sequential collections
```cpp
QList<int> numbers = {10, 20, 30, 40, 50};
numbers.append(60);     // or push_back(60)
numbers[1] = 999;       // zero-based access / modification (or .at(i))
numbers.removeAt(2);
```

Common operations: `append`, `prepend`, `insert`, `removeAt`, `removeFirst`, `removeLast`, `removeOne`, `removeAll`, `clear`, `size`, `isEmpty`, `contains`, `indexOf`.

### 4. Iterating cleanly
- `for (int value : numbers)` — iterates over **copies** (mutating `value` does not mutate `numbers`).
- `for (int &value : numbers)` — iterates by **reference** (modifies elements in place).
- `for (const int &value : numbers)` — **read-only reference** (avoids copying larger objects).

### 5. `QList` vs. `QVector` in Qt 6
In Qt 6, `QVector` is an alias for `QList`—focus on `QList` in modern Qt 6 code rather than legacy Qt 5 differences.

### 6. `QStringList`
Specialized `QList<QString>` with helpers like `contains()`, `indexOf()`, and `join(", ")`:

```cpp
QStringList processes = {"Chrome", "Explorer", "QtCreator"};
processes.append("Notepad");
qDebug() << processes.join(", "); // "Chrome, Explorer, QtCreator, Notepad"
```

### 7. `QMap<K, V>` — sorted key-value pairs
Maps keys to values and iterates in **sorted key order** (not insertion order):

```cpp
QMap<QString, double> usage;
usage["CPU"] = 25.1;
usage["RAM"] = 68.2;
usage.insert("Network", 10.7);

if (usage.contains("CPU")) {
    qDebug() << usage["CPU"];
}

for (auto it = usage.cbegin(); it != usage.cend(); ++it) {
    qDebug() << it.key() << ":" << it.value();
}
```

### 8. `QHash<K, V>` vs. `QMap<K, V>`

| Feature | `QMap` | `QHash` |
|---|---|---|
| Storage concept | Ordered map | Hash table |
| Key order | Sorted by key | Unspecified |
| Lookup complexity | $O(\log n)$ | Average $O(1)$ |
| Best when | Sorted iteration / ordered ranges matter | Fast key lookup without sorting |

Choose based on requirements and workload—not Big-O alone.

### 9. `QSet<T>` — unique values & set operations
`QSet` stores distinct elements without guaranteed order (`insert`, `contains`, `size`). It easily deduplicates a `QStringList`:
```cpp
QSet<QString> uniqueNames(names.begin(), names.end());
```

Set operations on `QSet<int> A = {1, 2, 3, 4, 5}; QSet<int> B = {4, 5, 6, 7, 8};`:
- **Union:** `A.united(B)` → `{1, 2, 3, 4, 5, 6, 7, 8}` (returns a new set).
- **Intersection:** `A.intersect(B)` → `{4, 5}` (**mutates `A`**—copy first if you need to preserve `A`).
- **Difference:** `A.subtract(B)` → `{1, 2, 3}` (**mutates `A`**—copy first if you need to preserve `A`).

### 10. Container decision guide
- Sequence of values → `QList<T>`
- Strings only → `QStringList`
- Sorted key-value pairs → `QMap<K, V>`
- Fast unsorted key-value lookup → `QHash<K, V>`
- Unique elements / membership / diffs → `QSet<T>`
- Mixed/dynamic types (JSON, flexible payloads) → `QVariantList` / `QVariantMap` (prefer strongly typed containers when types are known).

### 11. Implicit sharing (Copy-On-Write)
Qt containers use **implicit sharing (COW)**: copying `QList<int> copy = original;` shares the underlying buffer until one side mutates it (`copy[0] = 999;`), at which point Qt detaches and allocates independent storage. Value passing is cheap, though mutating a shared container can trigger a detach copy.

### 12. Iterators, sorting, and searching
- `begin()` / `end()` (mutable) and `cbegin()` / `cend()` (read-only); `end()` points **one past the last element**.
- Standard `<algorithm>` works directly with Qt iterators:
  ```cpp
  std::sort(cpu.begin(), cpu.end());
  auto it = std::find(cpu.begin(), cpu.end(), 60);
  if (it != cpu.end()) { /* found */ }
  ```

### 13. Practical System Monitor example
See [lesson39_qt_containers/](examples/lesson39_qt_containers/) combining `QList<double>`, `QMap<QString, double>`, `QStringList`, and `QSet<QString>`.

### 14. Common mistakes to avoid
1. Out-of-bounds indexing (`numbers[10]` on a 3-element list).
2. Assuming `QMap` preserves insertion order (it sorts by key).
3. Assuming `QSet` preserves insertion order.
4. Assuming copies are free even when mutated (detachment copies).
5. Modifying/removing elements carelessly while iterating (can invalidate iterators).

### 15. Practice exercises
Starter folder: [lesson39_containers_practice/](exercises/lesson39_containers_practice/)

1. **`QList<int>`:** Start with `{10, 20, 30, 40, 50}`, append `60`, remove `30`, change `40` to `400`, and print `{10, 20, 400, 50, 60}`.
2. **`QStringList`:** Create 5 app names, append one, check `contains("Chrome")`, find `indexOf("VS Code")`, and `join(" | ")`.
3. **`QMap`:** Store `CPU=35.5`, `RAM=82.0`, `GPU=92.5`; print RAM, update CPU to `65.0`, add `Disk=40.0`, print all pairs, and find the highest metric.
4. **`QSet`:** Compute union, intersection, and difference (`A - B`) on `{1..5}` and `{4..8}` without losing your original sets.
5. **Design choice:** Pick and justify the right container for each System Monitor requirement.

### 16. Lesson recap
Choose containers by data shape: sequences (`QList`/`QStringList`), sorted vs. hashed key-value (`QMap`/`QHash`), uniqueness (`QSet`), or mixed-type dynamic records (`QVariantList`/`QVariantMap`).

**Next up:** Lesson 40: Qt Container Deep Dive — growth, iterator invalidation, safe removal, sorting, filtering, and practical data processing.

---

## Lesson 40: Qt Containers Deep Dive — Efficiency, Iterators, Sorting, and Filtering

### 1. Reallocations, `size()`, and `capacity()`
When an array-backed container runs out of allocated room on `append()`, it allocates a larger buffer, moves/copies existing elements, adds the new element, and frees the old buffer.
- **`size()`:** number of elements currently stored.
- **`capacity()`:** elements that fit in currently allocated storage before a reallocation (implementation detail—not a guarantee against detachment/growth).

### 2. `reserve()`
When building a large collection of known approximate size (e.g., 10,000 CPU samples):

```cpp
QList<double> cpuHistory;
cpuHistory.reserve(10000);
```

Pre-allocating reduces repeated reallocations during appends. Don't call `reserve()` blindly on tiny lists or you may allocate unused memory.

### 3. Why middle removals can be expensive
Because `QList` maintains a contiguous sequence, `removeAt(1)` shifts subsequent elements left. Indexing (`at()`) and appending are generally fast, whereas frequent middle insertions/removals shift elements.

### 4. Iterator invalidation trap
Calling `numbers.erase(it)` inside a `for (...; ++it)` loop invalidates `it`—advancing the invalidated iterator on the next step causes **undefined behavior**. Modifying operations (reallocation, shifting, erasing, detaching) can invalidate iterators.

### 5. Safe erase-while-iterating pattern
`erase(it)` returns a valid iterator to the element **following** the erased one—only increment `++it` in the `else` branch:

```cpp
for (auto it = numbers.begin(); it != numbers.end();) {
    if (*it > 25) {
        it = numbers.erase(it);
    } else {
        ++it;
    }
}
```

### 6. Simpler conditional removal: `removeIf()`
```cpp
numbers.removeIf([](int value) {
    return value > 25;
});
```
*(Modifies `numbers` in place.)*

### 7. Filtering without mutating the source
When you need to preserve the full history while displaying only matching entries (e.g., `cpu > 80.0`), append matches into a separate `QList<double> highUsage;` instead of calling `removeIf()`.

### 8. Sorting custom structs with a comparator lambda
```cpp
std::sort(processes.begin(), processes.end(),
          [](const Process &a, const Process &b) {
              return a.cpuUsage > b.cpuUsage; // descending
          });
```

### 9. Iteration access modes
- `for (QString name : names)` — copies per iteration
- `for (QString &name : names)` — mutates elements in place
- `for (const QString &name : names)` — read-only default without deep copies

### 10. Lookup complexity (`QList` vs. `QMap` vs. `QHash`)
- Linear scan on `QList`: $O(n)$
- `QMap` ordered lookup: $O(\log n)$
- `QHash` hash-table lookup: average $O(1)$

Choose based on ordering needs, workload, memory footprint, and measurements.

### 11. Implicit sharing & avoiding accidental detach (`at()` vs. `[]`)
If `second` shares data with `first` (`QList<int> second = first;`), calling non-const `second[0]` can trigger a **copy-on-write detach** because `operator[]` returns a mutable reference. Use **`second.at(0)`** and **`cbegin()` / `cend()`** for read-only access.

### 12. Mini-project — Process Manager data layer
See [lesson40_process_manager/](examples/lesson40_process_manager/) combining `QList<Process>`, descending `std::sort` by CPU, high-CPU filtering, and `removeIf()` for processes over 4000 MB RAM.

### 13. Self-check quiz
1. What is the difference between `size()` and `capacity()`?
2. What does `removeIf()` do (and does it mutate the container)?
3. After `QList::erase(it)`, what must you do before the next iteration?
4. Which is safest for read-only indexed access on a shared `QList`: `at()` or non-const `[]`?
5. What is the average lookup complexity of `QHash` vs. `QMap` vs. linear scan?

### 14. Lesson recap

| Concept | Takeaway |
|---|---|
| `size()` / `capacity()` / `reserve()` | Stored count vs. allocated buffer; pre-allocate large known lists |
| Iterator invalidation | Never `++it` an erased iterator; use `it = container.erase(it)` or `removeIf()` |
| Filtering vs. `removeIf()` | New list preserves original; `removeIf()` mutates in place |
| `std::sort` + lambda | Orders custom structs by any field |
| `at()` & `cbegin()`/`cend()` | Avoid unnecessary copy-on-write detachment on reads |

**Next up:** Lesson 41: `QTimer` and Qt Event Processing — building live, continuously updating applications without freezing the GUI (connects to [A6 — Basic Qt Classes](../../PART_A_Beginners/A6_Basic_Qt_Classes/reading.md)).

---

## Connect it
