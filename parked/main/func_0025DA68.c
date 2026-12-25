/* score 550, 15 rows differ: 316 bytes against the disc's 312. */
#include "common.h"

extern s32 D_002E6AF4;
extern s8 D_0040B850[];
extern s8 D_0040C250[];
extern void func_00260408(void), func_002604D8(void), func_00260808(void);
extern s8 *func_00290250(s8 *, s8 *, s32, s32, s32);
extern s8 *func_00290338(s8 *);
extern void func_00260530(s8 *, s32);
extern s32 func_0029C6E4(s8 *);
extern void func_002A6A80(const char *);
extern char D_003FD1D0[];

void func_0025DA68(void) {
    s32 i;
    s8 *end;
    s32 n;

    if (D_002E6AF4 != 0) {
        func_00260408();
        func_002604D8();
        for (i = 0; i < D_002E6AF4;) {
            s32 x = D_0040B850[i++];
            s32 y = D_0040B850[i++];
            s8 *s = &D_0040B850[i++];

            end = func_00290250(D_0040C250, s, x, y, 7);
            func_00260530(D_0040C250, (end - D_0040C250) >> 4);
            i += func_0029C6E4(s);
        }
        end = func_00290338(D_0040C250);
        n = (end - D_0040C250) >> 4;
        if (n >= 0x100) {
            func_002A6A80(D_003FD1D0);
        }
        func_00260530(D_0040C250, n);
        func_00260808();
    }
}

