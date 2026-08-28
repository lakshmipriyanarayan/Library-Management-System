# Library Management System (C++)

A console-based library management system written in modern C++ (C++17),
demonstrating object-oriented design, STL usage, and file-based persistence.

## Features

- Add / remove books from the catalog
- Search books by title or author (case-insensitive substring match)
- Register library members
- Issue and return books, with per-member borrow tracking
- Data persists across runs using plain-text files (`data/books.txt`, `data/members.txt`)

## Project Structure

```
LibraryManagementSystem/
├── include/
│   ├── Book.h
│   ├── Member.h
│   └── Library.h
├── src/
│   ├── Book.cpp
│   ├── Member.cpp
│   ├── Library.cpp
│   └── main.cpp
├── data/                  # created at first run if missing
├── Makefile
└── README.md
```

## Design

- **Book** and **Member** are simple data classes with serialization helpers
  (`toFileLine` / `fromFileLine`) so the `Library` class doesn't need to know
  file format details.
- **Library** is the core service layer: it owns the in-memory catalog and
  member list, enforces rules (e.g. you can't issue an already-issued book),
  and persists to disk after every mutating operation.
- **main.cpp** is a thin menu-driven CLI that only handles I/O and delegates
  all logic to `Library`.

This separation (data / service / UI) is a small-scale example of layered
architecture, which is worth pointing out if asked about design choices.

## Build & Run

Requires a C++17 compiler (g++ or clang++) and `make`.

```bash
make        # builds the `library_system` binary
make run    # builds (if needed) and runs it
make clean  # removes the binary
```

If you don't have `make`, you can compile directly:

```bash
g++ -std=c++17 -Wall -Iinclude -o library_system src/main.cpp src/Book.cpp src/Member.cpp src/Library.cpp
```

## Possible Extensions

- Due dates and overdue fines
- Multiple copies per book (track quantity instead of a single issued flag)
- CSV export/import
- Unit tests (e.g. with Catch2 or GoogleTest)
- Swap the flat-file storage for SQLite
