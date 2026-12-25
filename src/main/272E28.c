#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} H;
extern s32 func_00259FA8(H *, u8 *, s32);
extern void func_00272C20(u8 *, s32, s32, s32);
extern void *func_00255330(char *, s32);
extern s32 func_00254F70(void *, s32 *);
extern void func_00255538(void *, s32, u8 *);
extern void func_00254D90(void *);
extern u8 D_00BBB500[];
extern char D_003FE4A0[];
extern void func_002A6A80(char *, ...);

s32 func_00272E28(u8 *a, s32 b) {
    H h;
    u8 buf[0x10];
    s32 r = func_00259FA8(&h, buf, b);

    if (r == 0) {
        return 0;
    }
    func_00272C20(a + 0x18, h.unk0, h.unk4, h.unk6);
    return r;
}

s32 thTex_fread(char *name) {
    s32 result = 0;
    void *f = func_00255330(name, 0);
    s32 size;

    if (f != 0) {
        size = 0;
        if (func_00254F70(f, &size) != 0) {
            if (size > 0x100020) {
                func_002A6A80(D_003FE4A0, size, 0x100020);
                for (;;) {
                }
            }
            func_00255538(f, size >> 11, D_00BBB500);
        }
        func_00254D90(f);
        result = 1;
    }
    return result;
}
