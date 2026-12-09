# minigrep

A lightweight command-line text search utility written in C, inspired by the Unix `grep` command.

`minigrep` searches files for lines containing a specified query and supports several options for controlling how matches are displayed and interpreted.

## Features

- Basic text searching
- `-n` — Display line numbers for matching lines.
- `-c` — Count the number of matching lines.
- `-l` — Display the filename if a match is found.
- `-q` — Quiet mode; suppress output and return an appropriate exit status.
- `-i` — Perform case-insensitive searches.
- `-v` — Invert matching and display lines that do not match the query.
- `-w` — Match whole words only.
- Combined command-line flags (e.g. `-in`, `-wi`).
- Handles files without a trailing newline.

## Requirements

- GCC or another C compiler
- GNU Make
- Linux or a POSIX-compatible environment

## Installation

Clone the repository:

```bash
git clone git@github.com:sean-zhanje/minigrep.git
cd minigrep
```

Compile the program:

```bash
make
```

## Usage

```bash
./minigrep [OPTIONS] <query> <file>
```

### Available options

| Option | Description |
|---|---|
| `-n` | Display line numbers |
| `-c` | Count matching lines |
| `-l` | Display the filename if a match is found |
| `-q` | Quiet mode; suppress output |
| `-i` | Ignore case when searching |
| `-v` | Invert matching |
| `-w` | Match whole words only |

Options can be combined.

## Examples

Search for lines containing `hello`:

```bash
./minigrep hello sample.txt
```

Display matching lines with line numbers:

```bash
./minigrep -n hello sample.txt
```

Count matching lines:

```bash
./minigrep -c hello sample.txt
```

Search without considering letter case:

```bash
./minigrep -i HELLO sample.txt
```

Display lines that do not contain `hello`:

```bash
./minigrep -v hello sample.txt
```

Match whole words only:

```bash
./minigrep -w hello sample.txt
```

Combine options:

```bash
./minigrep -in hello sample.txt
./minigrep -wi HELLO sample.txt
./minigrep -vc hello sample.txt
```

## Running Tests

Run the test suite using:

```bash
make test
```

The test suite checks basic searching, command-line options, combined flags, edge cases and file handling.

To clean compiled binaries:

```bash
make clean
```

## Project Structure

```text
minigrep/
├── src/
│   ├── main.c
│   ├── search.c
│   ├── search.h
│   ├── options.c
│   └── options.h
├── tests/
│   ├── sample.txt
│   ├── no_newline.txt
│   └── test.sh
├── Makefile
├── .gitignore
└── README.md
```

## Learning Goals

This project is part of my journey learning systems programming in C. It focuses on:

- String manipulation and searching
- Pointers and dynamic memory allocation
- File handling and POSIX functions
- Command-line argument parsing
- Modular program design
- Testing and debugging

## Future Improvements

- Support searching multiple files.
- Add recursive directory searching.
- Implement regular expression matching.
- Add coloured search results.
- Improve error handling and command-line validation.

---

**Built with C.**