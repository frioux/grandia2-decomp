/* score 615: the upper half of the output buffer address is kept in a register where the disc loads it again. */
#include "common.h"

typedef struct {
    s32 pad0;
    s32 format;
    s32 pad8[3];
    u32 size;
    s32 pad18;
    s32 addr;
} Texture;

typedef struct {
    void *file;
    s32 pad4[5];
    Texture sub;
} Handle;

typedef struct {
    s32 pad0;
    void *data;
    s32 size;
} Image;

extern char D_003FE360[];
extern char D_003FE3A0[];
extern char D_003FE3E8[];
extern u8 D_00BBB380[];
extern u8 D_00BBB500[];
extern u8 D_00CBB520[];
void scePrintf(const char *, ...);
Image *func_00272A68(void *);
void *memcpy(void *, const void *, u32);
s32 func_00273DF0(s32);
u32 func_00273CF8(Texture *);
u32 func_00273D48(Texture *);
void sceGsSetDefStoreImage(void *, s16, s16, s16, s16, s16, s16, s16);
void sceGsExecStoreImage(void *, void *);
void FlushCache(s32);
void func_00285B18(s32, s32);
s32 func_00270580(s32, s32, u8 *, u8 *);

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

/* the pixels of a texture: from its file, or read back from the GS */
u8 *thTex_Get_Image(Handle *handle) {
    Texture *t;
    Image *image;
    s16 psm;
    u32 w;
    u32 h;
    u8 *out;

    t = &handle->sub;
    if (t->size * 2 > 0x100020) {
        scePrintf(D_003FE360, t->size * 2, 0x100020);
        for (;;) {
        }
    }
    if (t->addr == 0) {
        image = func_00272A68(handle->file);
        if (image->size > 0x200040) {
            scePrintf(D_003FE3A0, image->size, 0x200040);
            for (;;) {
            }
        }
        memcpy(D_00BBB500, image->data, image->size);
    } else {
        psm = func_00273DF0(t->format);
        if (psm == 0x14) {
            w = func_00273CF8(t) >> 1;
            h = func_00273D48(t) >> 2;
            if (t->size * 2 <= 0x100020) {
                out = D_00CBB520;
                sceGsSetDefStoreImage(D_00BBB380, t->addr, (w + 0x3F) >> 6, 0, 0, 0, w, h);
                FlushCache(0);
            } else {
                scePrintf(D_003FE3E8, t->size * 2, 0x100020);
                for (;;) {
                }
            }
            disable();
            sceGsExecStoreImage(D_00BBB380, out);
            func_00285B18(0, 0);
            __asm__ volatile("ei");
            w = func_00273CF8(t);
            h = func_00273D48(t);
            func_00270580(w, h, D_00BBB500, out);
        } else {
            sceGsSetDefStoreImage(D_00BBB380, t->addr, (func_00273CF8(t) + 0x3F) >> 6, psm, 0, 0,
                                  func_00273CF8(t), func_00273D48(t));
            FlushCache(0);
            disable();
            sceGsExecStoreImage(D_00BBB380, D_00BBB500);
            func_00285B18(0, 0);
            __asm__ volatile("ei");
        }
    }
    return D_00BBB500;
}
