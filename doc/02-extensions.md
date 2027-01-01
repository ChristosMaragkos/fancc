# Language Extensions

This chapter documents the target-independent language extensions implemented by `fancc`. For information about a backend's
selection of target-dependent extensions, please refer to that specific module's documentation.

`fancc` implements a number of extensions beyond what is defined by the C99 standard to help both the developer
in their productivity and the compiler in its code generation.
These include:

## Language Features

These extensions constitute miscellaneous additions to the language. Some are added by later revisions of the C standard.

- Binary literals: Integer constants can be formatted in base-2 using the prefix `0b` or `0B`, followed by any amount of the digits 0 and 1.
They otherwise follow the same rules as hex literals. Examples: `0b0110` `0B10111011`.
This feature can be disabled by passing the `--no-binary-literals` flag to `fancc` from the command line.

## Qualifiers

These extensions are implemented as custom qualifiers, marked by a leading double-underscore (`__`).
They alter the semantics of the variable, type or function they are applied to.

- `__noreturn`: Functions annotated as `__noreturn` must not return in any code path.
The compiler checks that the function's return type is `void`, and will emit a diagnostic error if it is not:
`Function 'function_name' marked as '__noreturn' must be of type 'void'`. Implicit/automatic returns from the end of a
`void` function also count. In other words, the function must end with `exit` or `abort` (or another `__noreturn` function)
in all paths, otherwise emitting a separate diagnostic for each return encountered.

- `__noinline`: Functions marked as `__noinline` signal to the compiler never to replace calls to them with their body
(an optimization known as inlining). This qualifier conflicts with the `inline` keyword, so the compiler checks that
the annotated function is not marked as `inline` as well, and will emit a diagnostic error in such cases:
`Function 'function_name' cannot be marked as 'inline' and '__noinline' at the same time`.

- `__packed`: `struct` definitions marked as `__packed` do not have padding inserted between their fields for the purposes of
alignment. Take care using this extension as it can result in alignment faults in many architectures.
This qualifier has no effect if the target platform configures `fancc` not to align data (which is common in many FPGA processors).
Lastly, `union` types have no notion of padding, so this qualifier may not be applied to them.

- `__alignof`: Accepts a single argument like `sizeof` does, but is substituted by the alignment (in bytes) of the argument, or its type, typed as size_t.

- `__notnull`: Pointers in function return types and parameters annotated with this qualifier signal to the compiler (and the developer)
that they can never be `NULL`. More correctly:

    - When applied to a function return type, it signals that the callee (the function) will never return `NULL`. An example
    could be a `malloc` wrapper that internally aborts if the allocation fails.

    - When applied to a function parameter, it demands that the caller never assigns `NULL` to that parameter.

    - Obvious violations of this contract, such as returning literal `NULL` or passing literal `NULL`, are caught by the compiler
    and a relevant diagnostic is emitted.

    - As a result of the above, the compiler is allowed to assume that assigning a `NULL` pointer to a `__notnull`-qualified value 
    (a function parameter or return) can never happen. Thus, such an event is treated as undefined behavior,
    and the optimizer may fold `NULL` checks to true or false and eliminate branches.

    - The qualifier may only be applied to pointer types and the correct syntax is: `<type> *__notnull <name>`. It can not
    be applied to variables or struct/union fields, however, as it is not always safe to assume a `__notnull`
    field or variable will contain a valid value (such as when declaring but not initializing).
    This may be changed in future versions (for example, to require initialization when declaring a `notnull` variable/struct field).

    - At the top level, weakening (`int` *`__notnull` --> `int` *) is implicit, whereas strengthening requires a provably 
    non-null expression (such as the address-of operator on a valid object, or assignment to the result of a function returning `__notnull`).

    - At nested pointer levels, `__notnull` must match exactly. Neither adding nor dropping it is allowed because the nested pointer
    may be aliased or modified through another pointer. Here, any conversion, including explicit casts, is undefined behavior.

    - Note that
