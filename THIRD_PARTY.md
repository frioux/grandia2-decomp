# Third-party code

## GCC runtime library (libgcc)

`src/lib/fp-bit.c`, `src/lib/fp-bit.h` and `src/lib/muldi3.c` are derived
from GCC's `gcc/config/fp-bit.c` and `gcc/libgcc2.c`, Copyright (C) Free
Software Foundation, Inc. The game's programs were linked with this library,
and these files rebuild the same code. They are distributed under the GNU
General Public License, version 2 or later, with GCC's exception for its
runtime library: the compiled files may be linked into other programs
without restriction. The license text is at
https://www.gnu.org/licenses/old-licenses/gpl-2.0.html.
