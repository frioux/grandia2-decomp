#include "common.h"

void func_00254F80(void) {
}

typedef struct  {
    s32 unk0;
    s32 handle;
    s32 unk8[4];
    s32 pos;
    s32 count;
    u8 *buffer;
    s32 unk24[11];
    s16 state;
} F;
extern void func_00279E00(void);
extern void iopUpdate(void);
extern s32 fsAvailable(s32, void *);
extern s32 fsTransfer(s32, void *, s32);
extern void FlushCache(s32);

s32 func_00254F88(F *f) {
    s32 n;
    s32 got;
    if ((f->state == 2) && (f->buffer != 0)) {
        func_00279E00();
        iopUpdate();
        n = fsAvailable(f->handle, 0);
        if (n != 0) {
            FlushCache(0);
            got = fsTransfer(f->handle, f->buffer, n);
            if (got != n) {
                return 5;
            }
            f->pos += got;
            f->buffer += got << 11;
        }
        if (f->pos == f->count) {
            f->state = 0;
            f->count = 0;
            f->pos = 0;
            return 1;
        }
    } else
        if (f->state == 1) {
        f->state = 0;
        return 1;
    }
    return f->state;
}
