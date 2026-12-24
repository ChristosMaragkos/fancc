# `fancc` Compiler Specification

## Overview

- Language: Initially strict C99, without language extensions. Once `fancc` can pass the triple test, the language extensions it itself implements may be used.
- Preprocessor: Thomas Pornin's `ucpp` C99 preprocessor is vendored. It processes source text into tokens which will then be passed
through a wrapper function to convert them into the compiler's own token struct.
- Retargetability & Optimization: C code will first be lowered to three-address-code. Then optimizations will be run in passes. Afterwards, the intermediate code
will be handed to the machine backend to be lowered into assembly. Optionally, targets may be given the option to perform peephole
optimizations over their generated code. To achieve this, both kinds of generated code (TAC and Assembly) will be represented using doubly-linked
lists.
- Backend-specific features: Backends will be allowed to implement their own qualifiers for variables and functions.
Symbol definitions will get immediately handed to the back-end upon evaluation to mutate their state according to the qualifiers found.
For example, a 2-byte pointer, when qualified with `__far`, may be turned into a 4-byte pointer by the backend.
- A select few target-independent language extensions, such as:
    - Binary literals
    - Digit separators
    - Target-independent qualifiers (such as `__noreturn` or `__noinline`)

> [!NOTE]
> The triple test checks whether the compiler can compile its own source code successfully.
> GCC will compile the first version of `fancc`, that version of `fancc` will compile itself, which will then
> compile itself again. If all executables produce the same behavior the test is considered as passed.

## Deferred Features

The compiler will first implement only a subset of the full C99 specification. The below features are planned to be added at a later date:

- Variable-length arrays
- Flexible array members
- Bit fields

Once the compiler interface is stable, the above features will be implemented in stages. As long as a feature required for C99 standard conformance
is considered incomplete, using it will require opting in with the -F CLI flag (e.g. `-Fbitfields -Fvla -Fflexible-array-members`). When the implementation
of a feature is considered complete and stable, its relevant CLI flag will be removed and the feature itself will be on by default.
