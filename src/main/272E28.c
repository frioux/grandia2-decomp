#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} H;
extern s32 njLoadPvrHeader(H *, u8 *, s32);
extern void thTexSetFormat(u8 *, s32, s32, s32);
extern void *gdFsOpen(char *, s32);
extern s32 gdFsGetFileSize(void *, s32 *);
extern void gdFsRead(void *, s32, u8 *);
extern void gdFsClose(void *);
extern u8 thTexWorkBuffer[];
extern char D_003FE4A0[];
extern void scePrintf(char *, ...);

s32 thTexReadHeader(u8 *a, s32 b) {
    H h;
    u8 buf[0x10];
    s32 r = njLoadPvrHeader(&h, buf, b);

    if (r == 0) {
        return 0;
    }
    thTexSetFormat(a + 0x18, h.unk0, h.unk4, h.unk6);
    return r;
}

s32 thTex_fread(char *name) {
    s32 result = 0;
    void *f = gdFsOpen(name, 0);
    s32 size;

    if (f != 0) {
        size = 0;
        if (gdFsGetFileSize(f, &size) != 0) {
            if (size > 0x100020) {
                scePrintf(D_003FE4A0, size, 0x100020);
                for (;;) {
                }
            }
            gdFsRead(f, size >> 11, thTexWorkBuffer);
        }
        gdFsClose(f);
        result = 1;
    }
    return result;
}
