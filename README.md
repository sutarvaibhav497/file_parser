# File Parser (C++)

A lightweight C++ parsing project built around a common `Parser` interface with concrete implementations for **CSV**, **JSON**, and **INI** files.

## Features

* **Unified Parser Interface:** A base `Parser` interface defining `read_file` and `show_file` for polymorphic use.
* **Concrete Parsers:**
  * `csv_parser` — Reads and displays CSV files.
  * `json_parser` — Reads and displays JSON files.
  * `ini_parser` — Reads and displays INI files.

## Architecture

```text
Input File (.csv / .json / .ini)
        │
        ▼
  Parser Interface (read_file / show_file)
   ├── csv_parser
   ├── json_parser
   └── ini_parser
```

## Project Structure
```text
            .
            ├── CMakeLists.txt
            ├── README.md
            ├── data
            │   ├── data.csv
            │   ├── data.ini
            │   └── data.json
            ├── include
            │   ├── csv_reader.hpp
            │   ├── ini_reader.hpp
            │   ├── json_reader.hpp
            │   └── parser.hpp
            └── src
                ├── csv_reader.cpp
                ├── ini_reader.cpp
                ├── json_reader.cpp
                ├── main.cpp
                └── parser.cpp
```

## Building

Compile with a C++17 (or newer) compatible compiler:

```bash
    mkdir build && cd build
    cmake ..
    make
    ./file_parser <file_path>
```


## Usage

1. Instantiate the appropriate parser (`csv_parser`, `json_parser`, or `ini_parser`).
2. Call `read_file` to load and parse the target file.
3. Call `show_file` to display the parsed contents.

## Project Status

**Completed:**

* Base `Parser` interface (`read_file`, `show_file`)
* `csv_parser` implementation
* `json_parser` implementation
* `ini_parser` implementation
