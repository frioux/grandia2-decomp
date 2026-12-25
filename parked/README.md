# Parked functions

Work-in-progress C that does not match yet: `parked/<binary>/<func>.c`, a
complete file (`#include "common.h"`, the declarations, the function, and
`/* G: 8 */` if it needs small data). Nothing here is compiled into the build;
`tools/fast/check.py`, `tools/fast/levers.py` and `tools/permute.py` take it in
place of `src/` when you name the function. Delete the file once the function
matches and is in `src/`.
