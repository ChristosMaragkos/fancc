# Overview

`fancc` is an optimizing, portable and retargetable C99 compiler.
Its interface is split into two parts: one is target-independent (the "frontend") and one defines the target machine (the "backend").
The `ucpp` C99 pre-processor is included.

It implements a number of optimizations and language extensions in its frontend to support compilation for a wide
range of platforms. See [Extensions](./02-extensions.md) & [Optimizations](./03-optimizations.md) for more information.

## Legal

`fancc` is licensed under the MIT+No-AI license. See `fancc/LICENSE` for more details.

Furthermore, the `ucpp` pre-processor, written by Thomas Pornin, is vendored, and its license (BSD 3-clause)
and source code are kept under `fancc/vendored/ucpp/`.
