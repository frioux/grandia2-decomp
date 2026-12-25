/* score 180, 7 rows differ: 68 bytes against the disc's 72. */
#include "common.h"

typedef struct {
    u8 pad[4];
    u16 buttons;
    u8 pad2[0x1A];
} S;
extern void func_00252888(s32);
extern s32 func_00252EE0(s32, s32, S *);

u16 func_00253088(s32 a, s32 b) {
    S s;

    func_00252888(a);
    if (func_00252EE0(a, b, &s) != 0) {
    }
    return s.buttons;
}

