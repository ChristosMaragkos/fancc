# Language Extensions

This chapter documents the target-independent language extensions implemented by `fancc`. For information about a backend's
selection of target-dependent extensions (in the form of qualifiers), please refer to that specific module's documentation.

`fancc` implements a number of extensions beyond what is defined by the C99 standard to help both the developer
in their productivity and the compiler in its code generation. These include:

## Qualifiers

These extensions are implemented as custom qualifiers, marked by a leading double-underscore (`__`).
They alter the semantics of the variable, type or function they are applied to.

- `__noreturn`: Methods annotated as `__noreturn` must not return in any code path.
The compiler checks that the method's return type is `void`, and will emit a diagnostic error if it is not:
`Method 'method_name' marked as '__noreturn' must be of type 'void'`. Implicit/automatic returns from the end of a
`void` function also count. In other words, the function must end with `exit` or `abort` (or another `__noreturn` function)
in all paths, otherwise emitting a separate diagnostic for each return encountered.

- `__noinline`: Methods marked as `__noinline` signal to the compiler never to replace calls to them with their body
(an optimization known as inlining). This qualifier conflicts with the `inline` keyword, so the compiler checks that
the annotated function is not marked as `inline` as well, and will emit a diagnostic error in such cases:
`Method 'method_name' cannot be marked as 'inline' and '__noinline' at the same time`.

- `__packed`: `struct` definitions marked as `__packed` do not have padding inserted between their fields for the purposes of
alignment. Take care using this extension as it can result in alignment faults in many architectures.
This qualifier has no effect if the target platform configures `fancc` not to align data (which is common in many FPGA processors).
Lastly, `union` types have no notion of padding, so this qualifier may not be applied to them.

- `__notnull`: Pointer types annotated with this qualifier signal to the compiler (and the developer) that the value they are pointing to
can never be `NULL`. More correctly:

    - When applied to a function return type, it signals that the callee (the function) will never return `NULL`.

    - When applied to a function parameter, it demands that the caller never assigns `NULL` to that parameter.

    - Obvious violations of this contract (such as a function annotated as such returning `NULL`) are caught by the compiler
    and a relevant diagnostic is emitted.

    - As a result of the above, the compiler is allowed to assume that assigning a `NULL` pointer to a `__notnull`-qualified value 
    (such as a function parameter or local variable) can never happen. Thus, such an event is treated as undefined behavior,
    and the optimizer removes `NULL` checks (`if (ptr == NULL)`) entirely.

    - The qualifier may only be applied to pointer types and the correct syntax is: `<type> *__notnull <name>`, following standard C
    conventions about the interactions of qualifiers with the pointer and the pointee.
