# fancc

`fancc`, pronounced "Fancy-C" or just "fank", is a retargetable C compiler aiming for as much compatibility as possible with **ISO/IEC 9899:1999**, or C99.
It is aimed at all kinds of computer architectures with a focus on more constrained ones. Currently the compiler is being prototyped.

### Disclaimer of AI use
> No AI was, is, or will be used in the creation of this project. `fancc` will remain human-made software and the license reflects this.
> I ask that, if you plan to submit contributions, whether a CPU backend of a bug fix, you do not use AI.
> Read below for references used.

## References

The below sources were referenced during the making of this project:
- Compiler Construction: Principles and Practice by Kenneth C. Louden
- A Retargetable C Compiler: Design and Implementation by Christopher W. Fraser and David R. Hanson
- [A compiler writing journey](https://github.com/DoctorWkt/acwj) by Dr. Warren K. Toomey
- [Volker Barthelmann's C compiler](http://compilers.de/vbcc.html) (vbcc), by Dr. Volker Barthelmann

`fancc` also vendors the `ucpp` C99 preprocessor written by Thomas Pornin. Its license (BSD 3-clause) is included with the source in `fancc/vendored/ucpp`.

## Other Tools

If you need an assembler and a linker to complete the C toolchain, I suggest you take a look at [vasm](http://sun.hasenbraten.de/vasm/), the retargetable
assembler, and its companion linker [vlink](http://sun.hasenbraten.de/vlink/), both written by Frank Wille. `vasm` itself can be retargeted
to many architectures (I myself maintain a backend for my 16-bit fantasy console project, [BHMTH](https://github.com/ChristosMaragkos/behemoth))
and both tools support many output formats. The source code is distributed on request by Frank Wille himself.
