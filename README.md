# alisp

**alisp** is a small Lisp-like programming language written in C, inspired by the [*Build Your Own Lisp*](https://www.buildyourownlisp.com/) guide.

## Build

### Compile

```sh
make # debug
make debug
make release
make clean
make check # build and run a REPL smoke test
```

## Run

### REPL

```sh
./build/bin/alisp-dev
```

### Run a source file

```sh
./build/bin/alisp-dev examples/arith.al
```
