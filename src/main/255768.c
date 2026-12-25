#include "common.h"

typedef struct {
    s32 unk0;
    s32 handle;
    s32 unk8;
    s32 size;
    s32 unk10;
    s32 pos;
    s32 unk18[13];
    s16 open;
} F;
extern void func_00279E00(void);
extern void iopUpdate(void);
extern s32 fsSeek(s32, s32);

s32 func_00255768(F *f, s32 offset, s32 whence) {
    long size;
    s32 pos;

    if (f->open == 0) {
        return -0xA;
    }
    switch (whence) {
    case 0:
        pos = offset;
        break;
    case 1:
        pos = f->pos + offset;
        break;
    case 2:
        pos = (f->size - offset) - 1;
        break;
    default:
        return -0x10;
    }
    if (pos < 0) {
        return -0x11;
    }
    size = f->size;
    if (pos >= size) {
        return -0x11;
    }
    while (pos != fsSeek(f->handle, pos)) {
        func_00279E00();
        iopUpdate();
    }
    return 0;
}
