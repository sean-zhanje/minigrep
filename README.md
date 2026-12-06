# Minigrep

A lightweight command-line text search utility written in C, inspired by the Unix `grep` command.

## Features

- Search for a query within a text file.
- Display matching lines with their line numbers.
- Handle empty queries.
- Dynamically read lines of varying lengths using `getline()`.
- Report file-opening and reading errors.

## Requirements

- GCC or another compatible C compiler.
- GNU Make.
- A POSIX-compatible environment.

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
./minigrep <query> <file>
```

### Example

Given a file named `sample.txt`:

```text
Hello there!
This is a C programming project.
Say hello to the world.
Nothing interesting here.
hello again!
```

Run:

```bash
./minigrep hello tests/sample.txt
```

Output:

```text
3: Say hello to the world.
5: hello again!
```

Searches are currently case-sensitive.

## Project Structure

```text
minigrep/
├── src/
│   ├── main.c
│   ├── search.c
│   └── search.h
├── tests/
│   └── sample.txt
├── Makefile
├── .gitignore
└── README.md
```

## Building

The project uses a Makefile to compile the source files.

Compiler flags:

- `-std=c11` — use the C11 standard.
- `-Wall -Wextra` — enable common compiler warnings.
- `-Werror` — treat warnings as errors.
- `-Wpedantic` — enforce stricter standard compliance.
- `-g` — include debugging information.
- `-D_POSIX_C_SOURCE=200809L` — expose POSIX.1-2008 functionality, including `getline()`.

## Roadmap

- [x] Basic file searching.
- [x] Display matching line numbers.
- [x] Handle file and input errors.
- [ ] Add command-line flags (`-n`, `-c`, `-l`, `-q`).
- [ ] Implement case-insensitive searching.
- [ ] Implement inverted matching.
- [ ] Support searching multiple files.
- [ ] Add regular expression support.
- [ ] Add recursive directory searching.
- [ ] Improve automated testing.

## License

No license has been added yet.