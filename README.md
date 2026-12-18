# Chasm

Chasm is a hand-coded compiled language loosely based on C and C++ with unique syntax, manual memory management, and x86-64 NASM output. `cmc` is the compiler, written in C.

![MIT License](https://img.shields.io/badge/license-MIT-green)
![C11](https://img.shields.io/badge/C-11-blue)
![Status](https://img.shields.io/badge/status-lexer_stage-orange)
![Development](https://img.shields.io/badge/development-in_progress-yellow)
![Compiler](https://img.shields.io/badge/compiler-cmc_--_written_in_C-blue)

## Status

Chasm is currently in the lexer stage - it only lexes tokens for now.

### What's done
- identifiers
- keywords
- punctuation
- comments
- decimal numbers
- an error handling system
- prefix numbers (`0x`, `0b`, `0o`)
- characters
- strings

### What's to come (beyond)
- parsing
- x86-64 NASM generation

## Build

### Syntax Check

Run `make check` in your terminal to check syntax.
Example run:

```
--------------------------------
Checking syntax for:
src/*.h
--------------------------------
gcc -Wall -Wextra -std=c11 -Wshadow -Wformat=2 -Wundef -Werror -fsyntax-only src/*.h


--------------------------------
Checking syntax for:
src/*.c
--------------------------------
gcc -Wall -Wextra -std=c11 -Wshadow -Wformat=2 -Wundef -Werror -fsyntax-only src/*.c
Syntax check completed
```

### Debug Build

Run `make debug` in your terminal to compile a debug build (`-O0`).
Example run:

```
--------------------------------
Compiling executable (debug)
--------------------------------

gcc -Wall -Wextra -std=c11 -Wshadow -Wformat=2 -Wundef -Werror -O0 -ggdb  src/*.c -o cmc.exe
```

### Release Build

Run `make release` in your terminal to compile a release build (`-O2`).
Example run:

```
--------------------------------
Compiling executable (release)
--------------------------------

gcc -Wall -Wextra -std=c11 -O2 src/*.c -o cmc.exe
```

### Clean

Run `make clean` to remove all executable builds.
Example run:

```
Cleaning .gch files...
rm -f src/*.gch
All .gch files deleted


Cleaning executables...
rm -f chasm chasm.exe
All executables deleted
```

### Werror

`-Werror` is on by default via the `USE_WERROR` Makefile flag near the top of the Makefile.

### Windows

To build on Windows, you need MSYS2 with `mingw32-make`, with `C:\msys64\usr\bin` on `PATH`. There are no sanitizers there, so use WSL for those.

## Usage

Running `cmc` with no arguments currently gives this output:

```
cmc [--tokens|-t|--help|-h|--ast|-p] <file.cm>
```

The arguments in the usage output are detailed below.

### --tokens / -t

`--tokens` or `-t` both print the token output of the lexed file.

### --help / -h

Outputs the usage requirements as above.

### --ast / -p

Prints the AST (abstract syntax tree) of the file.

### file.cm

The file that is to be run by `cmc`.

## Project Structure

```
.github/
    ...
docs/
    chasm_spec.md
src/
    tests/
        test_tokens.c
    ast.c
    ast.h
    cmc.c
    directives.c
    directives.h
    errors.c
    errors.h
    keywords.c
    lexer.c
    lexer.h
    punctuation.c
    vector.c
    vector.h
tests/
    chasm/
        exp-t/
            *.tokens.expected
        *.cm
./
    .gitattributes
    .gitignore
    LICENSE
    Makefile
    README.md
```

## Tests

Each `.cm` test file in `tests/chasm/*` has a mirror expected output file in `tests/chasm/exp-t/*.tokens.expected` containing the token output, error output, and exit code.

The test runner can be used with this `make` target:

```
make test
```

This runs `make test-tokens`, which tests token output of each test file.

## Specification

See [`docs/chasm_spec.md`](./docs/chasm_spec.md).

See [the wiki](https://github.com/eliasglick1/Chasm/wiki) for error codes, keywords, etc.

## AI Assistance

Chasm and `cmc` are my own project. I designed the language, and I write the compiler's source code myself. I use Claude (Anthropic) as a coach and code reviewer, just like I'd use a tutor. It explains concepts, suggests approaches and trade-offs, points out bugs and edge cases, and helps me debug. I hand-write and understand every line of `cmc`. Claude also helped with documentation besides compiler code. It helped draft and proofread this README, the [Chasm specification](./docs/chasm_spec.md), and test `.cm` files with their expected output files found in the [`tests`](./tests) directory, and generated some data tables. I prefer to generally not use AI for code, but it is very helpful as a tool for a hobby project like this, being the one developer working on it.

## License

MIT - see [`LICENSE`](./LICENSE).
