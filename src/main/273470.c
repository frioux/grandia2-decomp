#include "common.h"

typedef struct {
    s32 w[11];
} S;

void func_00273470(S *src, S *dst) {
    *dst = *src;
}

typedef struct {
    s32 unk0;
    s32 group;
    s32 unk8;
    u32 width;
    u32 height;
    u32 handle;
} Entry;

typedef struct {
    u8 pad0[0x14];
    u32 image;
    u8 pad18[2];
    u16 format;
} Tex;

extern s32 func_00273DF0(s32);
extern u32 func_002730E8(Entry *);
extern u32 func_00273D98(u32, s32);
extern u8 *func_00273250(Tex *, u8 *, s32 *);
extern s32 func_00271FF0(Entry *);
extern void func_0026E6C8(void *, s32, u8 *, u8 *, s32, s32);
extern void func_0026D6B8(void *, s32, u8 *, u8 *, s32);
extern void scePrintf(char *, ...);
extern char D_003FE5C8[];
extern u8 D_00BBB500[];

/* Convert a texture's pixels to the form the GS takes, in a work buffer if the
 * caller gives none. */
u8 *thTex_Load_Conv(Tex *tex, u8 *data, s32 a2, u8 *out, s32 a4) {
    void *image = &tex->image;
    Entry *entry = (Entry *)&tex->pad18;
    s32 flag;
    s32 size;

    func_00273DF0(entry->group);
    entry->handle = func_002730E8(entry);
    if (out == 0) {
        size = func_00273D98(entry->width * entry->height, entry->group);
        if (size > 0x200040) {
            scePrintf(D_003FE5C8, size, 0x200040);
            for (;;) {
            }
        }
        out = D_00BBB500;
    }
    switch ((u32)(tex->format & 0x7F00)) {
    case 0x300:
    case 0x400:
    case 0x1000:
    case 0x1100:
        data = func_00273250(tex, data, &flag);
        if (func_00271FF0(entry)) {
            func_0026E6C8(image, flag, data, out, a2, a4);
        } else {
            func_0026D6B8(image, flag, data, out, a2);
        }
        break;
    default:
        if (func_00271FF0(entry)) {
            func_0026E6C8(image, 0, data, out, a2, a4);
        } else {
            func_0026D6B8(image, 0, data, out, a2);
        }
        break;
    }
    return out;
}
