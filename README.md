# Mini Programming Language Compiler

A Compiler Construction Lab project built with C, Flex, and Bison.
It performs lexical analysis, parsing, AST construction, semantic analysis,
and three-address code (TAC) generation. The executable also includes
an AST interpreter for demonstrations.

## Requirements

- C compiler, Make, and Flex
- GNU Bison 3.8.2 (tested)

## Build, run, and test on macOS

```sh
make -B BISON="$(brew --prefix bison)/bin/bison"
./src/compiler < tests/valid/basic.txt
make test BISON="$(brew --prefix bison)/bin/bison"
```

The sample emits `PRINT sum` in the TAC and prints `30` during execution.
Lexical, syntax, and semantic errors exit with status `1` and suppress TAC.

## Browser demo

Run this from the project root. It builds the compiler if needed and opens
the demo in your default browser.

```sh
make demo
```

Click **Run** for a valid example, or use **Type error example** to demonstrate
invalid input. Press Ctrl+C in Terminal to stop the server.
