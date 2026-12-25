#include "common.h"

extern s8 D_00236DF9;

typedef struct {
    u8 kind;
    u8 frame;
    u16 x;
    u16 y;
    u16 time;
} MsgCursor;

extern MsgCursor D_00236DB0;

void func_001957F8(s8 value) {
    D_00236DF9 = value;
}

void MsgCursorSet(u8 kind, u16 x, u16 y) {
    D_00236DB0.kind = kind;
    D_00236DB0.x = x;
    D_00236DB0.y = y;
    D_00236DB0.frame = 0;
    D_00236DB0.time = 0;
}
