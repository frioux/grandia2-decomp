#include "common.h"

typedef struct {
    u8 type;
    u8 c;
} Ev;
typedef struct {
    s32 unk0;
    s32 count;
    Ev buf[0x200];
} Queue;
s32 func_002A4A90(s32);
extern s32 D_003FA730;
extern s32 D_01149570;
extern Queue D_01149578;
s32 func_002A5A68(u32 arg0) {
    s32 i;

    if (arg0 >= 0x80 || D_003FA730 == 0) {
        return -1;
    }
    i = D_01149578.count & 0x1FF;
    D_01149578.count = i + 1;
    D_01149578.buf[i].type = 1;
    D_01149578.buf[i].c = arg0;
    func_002A4A90(D_01149570);
    return arg0;
}
