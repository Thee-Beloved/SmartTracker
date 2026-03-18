# SmartTracker (Modern C++ CLI Project)

A small **modern C++ (C++20)** command-line tool to track simple expenses. It demonstrates:

- **Modern C++ idioms** (std::filesystem, chrono, optional, structured data types)
- **Simple persistence** using CSV files
- **Clean code organization** with headers and implementation files
- **Cross-platform build** with `g++` (MSYS2 / MinGW on Windows)

## ✅ Build

From the workspace root (`c:\C++`):

```bat
build.bat
```

This will produce `SmartTracker.exe`.

## ▶️ Run

```bat
SmartTracker.exe
```

Data is stored in `smarttracker_data\expenses.csv` by default.

### Controls
- Use **Up/Down arrows** to move
- Press **Enter** to select
- Press **Q** to quit

## 🌟 Features

- Add new expenses (category, note, amount)
- List all expenses with timestamps
- Delete an expense by ID
- Show a quick summary (total spent + top category)

## 🧠 Extending

You can extend this project by:

- Adding filtering by date/category
- Exporting reports to JSON/CSV
- Adding unit tests (Catch2 / doctest)
- Adding command-line options (argparse)
