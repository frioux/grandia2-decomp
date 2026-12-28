#include "common.h"
/* G: 8 */

typedef struct {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x, y, w, h;
    s32 unk20;
} E;
extern E dbgWindows[];
extern s32 D_00401918, D_00401A5C;
extern void func_00290A30(E *);

void func_00290B88(void) {
    D_00401918 = 0;
    D_00401A5C = dbgWindows[0].next;
    if (dbgWindows[0].next != -1) {
        do {
            if ((dbgWindows[D_00401918].flags & 4) && !(dbgWindows[D_00401918].flags & 1)) {
                func_00290A30(&dbgWindows[D_00401918]);
            }
            D_00401918 = D_00401A5C;
            D_00401A5C = dbgWindows[D_00401A5C].next;
        } while (D_00401A5C != -1);
    }
}
