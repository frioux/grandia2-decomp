# Levers: what closes a mismatch with this compiler

Measured with ee-gcc 2.9-ee-991111 `-O2` on this code base. `tools/fast/levers.py`
tries all of them; this is what to try by hand, and in which order.

## Read the diff first

| What differs | Try |
| --- | --- |
| the same instructions in another order (stores, loads, argument setup) | swap neighbouring statements; m2c writes them in the order of the scheduled code, delay slots included |
| `sll` by too much, `addiu` offsets 2 or 4 times too big | m2c added a byte offset to a typed pointer: `(T *)((u8 *)p + n)` |
| every argument register is one or two too low (`a0` against `a2`) | parameters nothing reads are missing: m2c's `arg2` is the third parameter, declare the ones before it |
| `jal` and a return on the disc, `j` from your C | the source returns the value: `return f();` in a non-void function (give `f` a non-void type). A statement `f();` in last position becomes `j` |
| `lui v0` then `lw v1, N(v0)` against the same with `v1, v1` | a constant address cast (`*(s32 **)0x246D88`) against a variable (`extern s32 *D_00246D88;`) |
| `%gp_rel` or a folded address where the disc has `lui`/`addiu` | declare the global as an array and use `D_x[0]`; or `-G0`/`-G8` |
| `lhu`/`lh`, `lbu`/`lb`, `andi` present or missing | signedness or width of the local, parameter or `extern` |
| `dereference of non-pointer` from a draft | `*(u8 *)(expression)` |
| a call through the slot tables schedules differently | declare the pointer as returning `s32` |

## Yield

FIELD.BIN, two full sweeps of the m2c drafts (281 functions matched by levers;
a function can need several, "alone" counts those where one kind sufficed).
No draft matched as written: the ones that did had been taken already.

| Lever | Wins using it | Alone |
| --- | --- | --- |
| swap neighbouring statements | 144 | 131 |
| constant address as a variable | 44 | 40 |
| inline a temporary | 35 | 34 |
| byte offsets on typed pointers | 16 | 10 |
| return the value of the call at the end | 13 | 12 |
| add the unused leading parameters | 12 | 10 |
| add a temporary | 10 | 7 |
| global as an array | 10 | 3 |
| `extern` signedness or width | 9 | 7 |
| parameter or local type | 6 | 2 |
| other (operand order, early return, …) | 6 | 2 |

Spend hand time on
statement order and on what m2c got wrong (addresses, offsets, parameters)
first.
