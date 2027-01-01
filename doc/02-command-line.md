# Command Line Options

`fancc` supports a few command-line options that are standard among production compilers and a few of its own.
This chapter lists them and describes their functionality.

The syntax for using `fancc` is: `fancc [options] <file>`

- `--max-errors=N`
-  `--max-errors N`

Sets the amount of errors that can be emitted before compilation aborts instantly to `N`. A value of zero is treated as
infinite, but even a single error will cause the compiler to fail and exit because it can't produce useful code.
If not provided, the default limit is ten.

- `--warnings-as-errors`

All warnings are emitted as errors instead, and they count towards the limit.

- `--no-binary-literals`

Disables binary integer literals (see [Extensions](/03-extensions.md#language-features)).

- `--dump-tokens`

If present, tokenize the file and produce a human-readable dump listing each token, then abort. Only for debug testing!

- `-o <file>`

Direct the output towards the provided file. If missing, the output will be saved to a file
with the same name as the input file, but with the `.asm` extension.

This file will be updated once more flags are implemented, and will be overhauled once a compiler driver is added.
