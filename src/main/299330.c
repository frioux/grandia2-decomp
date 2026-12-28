/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern void __unpack_d(s64 *, void *);

typedef struct {
    s32 a;
    s32 sign;
    s32 pad[6];
} Num160A98;
extern void __pack_d(void *);
typedef struct {
    s32 a, b, c;
    s32 pad;
    s64 d;
} Args160AD0;

void func_00299330(s64 value) {
    s64 in = value;
    Num160A98 n;

    __unpack_d(&in, &n);
    n.sign = n.sign == 0;
    __pack_d(&n);
}
