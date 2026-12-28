/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s32 low;
    s32 high;
} DWstruct;
typedef union {
    DWstruct s;
    s64 ll;
} DWunion;
s64 __muldi3(s64 u, s64 v) {
    DWunion w;
    DWunion uu, vv;

    uu.ll = u;
    vv.ll = v;

    w.ll = ({ DWunion __w; __asm__("multu %2,%3" : "=l"((u32)( __w.s.low)), "=h"((u32)(__w.s.high)) : "d"((u32)( uu.s.low)), "d"((u32)(  vv.s.low))); __w.ll; });
    w.s.high += ((u32)uu.s.low * (u32)vv.s.high + (u32)uu.s.high * (u32)vv.s.low);

    return w.ll;
}
