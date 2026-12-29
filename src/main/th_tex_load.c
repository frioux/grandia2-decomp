/* Textures: releasing them, reading PVR files and their codebooks. */
#include "common.h"
#include "th_tex.h"

typedef struct {
    u32 flags;
    s32 unk4;
    u32 wrap;
    s32 width;
    s32 height;
    u32 size;
    s32 bits;
} Texture;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} H;

typedef struct {
    s32 a;
    s32 unk4[5];
    u32 format;
    s32 unk1C[4];
    s32 size;
} TexHeader;

extern s32 thTexBufferFindIndex(u32);
extern void thTexBufferRemove(s32);
extern void gsMemFree(s32);
extern u32 *thTexMan_Find(u32);
extern void thTexMan_Delete(u32 *);
extern void thTexMemListDelete(u32);
extern s32 njLoadPvrHeader(H *, u8 *, s32);
extern void *gdFsOpen(char *, s32);
extern s32 gdFsGetFileSize(void *, s32 *);
extern void gdFsRead(void *, s32, u8 *);
extern void gdFsClose(void *);
extern u8 thTexWorkBuffer[];
extern void scePrintf(const char *, ...);
extern void *thTexMemListGet(void *);
extern void thTexInfoCopy(s32, void *);
extern void thTexLoadPixels(void *, s32, s32 *);
extern void *thTexMan_Entry(s32);
extern s32 thTexConvBuffer;
extern ThTexMemList *njTexMemList;
extern u32 njTexMemCount;
extern u8 thTexCodebooks[][0x800];
extern void njMemCopy16(s32, s32, s32);

u32 thTexDataSize(void *arg0);

s32 thTexRelease(ThTexMemList *t, s32 force) {
    s32 i;
    u32 *e;

    if (t->gbix == 0xFFFFFFFF) {
        return 0;
    }
    if (force == 0 && t->refs != 0 && --t->refs != 0) {
        return 1;
    }
    if (t->vram == 0) {
        i = thTexBufferFindIndex(t->gbix);
        if (i != -1) {
            thTexBufferRemove(i);
        }
    } else {
        gsMemFree(t->vram);
    }
    e = thTexMan_Find(t->gbix);
    if (e != 0) {
        thTexMan_Delete(e);
    }
    thTexMemListDelete(t->gbix);
    return 1;
}

/* Describe a texture from its format code. */
void thTexSetFormat(Texture *t, u32 format, s32 width, s32 height) {
    s32 type;
    u32 mode;
    s32 bits;

    t->width = width;
    t->height = height;
    t->flags = format << 16;
    if (format & 0x1000) {
        t->flags |= 3;
    } else {
        t->flags |= 2;
    }
    bits = 0;
    switch (format & 0xFF) {
    case 1:
        type = 1;
        mode = 0x08000000;
        break;
    case 0:
    case 5:
        type = 1;
        mode = 0;
        break;
    case 2:
    case 6:
        type = 3;
        mode = 0x10000000;
        break;
    case 3:
        type = 2;
        mode = 0x18000000;
        break;
    case 4:
        type = 2;
        mode = 0x20000000;
        break;
    }
    switch (format & 0x7F00) {
    case 0x100:
        bits = 4;
        break;
    case 0x200:
        bits = 5;
        break;
    case 0x300:
        bits = 8;
        break;
    case 0x600:
        bits = 0x21;
        mode = 0x28000000;
        type = 5;
        break;
    case 0x500:
        bits = 0x20;
        mode = 0x28000000;
        type = 5;
        break;
    case 0x800:
        bits = 0x21;
        mode = 0x30000000;
        type = 4;
        break;
    case 0x700:
        bits = 0x20;
        mode = 0x30000000;
        type = 4;
        break;
    case 0x900:
        break;
    case 0xB00:
        bits = 0x10;
        break;
    case 0x1000:
        bits = 8;
        break;
    case 0x400:
        bits = 9;
        break;
    case 0xD00:
        bits = 4;
        break;
    case 0xE00:
        break;
    case 0xF00:
        bits = 1;
        break;
    case 0x1100:
        bits = 9;
        break;
    }
    t->unk4 = type;
    t->wrap = mode;
    t->bits = bits;
    t->size = thTexDataSize(t);
}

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
                scePrintf(STR_003FE4A0, size, 0x100020);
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

s32 thTex_Load_TEXNAME(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v1;
    void *temp_v0;
    void *var_a0;
    var_a0 = (void *) 0xFFFFFFFF;
    if ((*((s32 *) (((u8 *) arg0) + 4))) & 0x800000) {
        var_a0 = *((void **) (((u8 *) arg0) + 8));
    }
    temp_v0 = thTexMemListGet(var_a0);
    *((void **) (((u8 *) arg0) + 8)) = temp_v0;
    if (temp_v0 == 0) {
        scePrintf(STR_003FE4D8);
        while (1) {
        }
    }
    if ((*((s32 *) (((u8 *) temp_v0) + 0x34))) != 0) {
        temp_s0 = *((s32 *) (((u8 *) temp_v0) + 0));
        thTexRelease(temp_v0, 1);
        *((s32 *) (((u8 *) temp_v0) + 0)) = temp_s0;
    }
    temp_v1 = *((s32 *) (((u8 *) arg0) + 4));
    if (temp_v1 & 0x40000000) {
        temp_a0 = *((s32 *) (((u8 *) arg0) + 0));
        if (temp_a0 != 0) {
            thTexInfoCopy(temp_a0, temp_v0 + 0x14);
        }
        thTexLoadPixels(temp_v0, *((s32 *) (((u8 *) temp_v0) + 0x14)), 0);
    } else
        if (temp_v1 & 0x10000000) {
        scePrintf(STR_003FE508);
    } else
        if (thTex_fread(*((s32 *) (((u8 *) arg0) + 0))) != 0) {
        temp_v0_2 = thTexReadHeader(temp_v0, (s32 *)thTexWorkBuffer);
        if (temp_v0_2 != 0) {
            thTexLoadPixels(temp_v0, temp_v0_2, &thTexConvBuffer);
        } else {
            scePrintf(STR_003FE550);
        }
    }
    *((void **) (((u8 *) thTexMan_Entry(*((s32 *) (((u8 *) temp_v0) + 0)))) + 4)) = temp_v0;
    *((u16 *) (((u8 *) temp_v0) + 0x40)) = (u16) ((*((u16 *) (((u8 *) temp_v0) + 0x40))) + 1);
    return 1;
}

s32 pvrIsPaletted(u32 arg0) {
    s32 temp_a0;

    temp_a0 = (arg0 >> 0x10) & 0x7F00;
    if ((temp_a0 == 0x500) || (temp_a0 == 0x600) || (temp_a0 == 0x700) || (temp_a0 == 0x800)) {
        return 1;
    }
    return 0;
}

u32 thTexDataSize(void *arg0) {
    u16 temp_t1;
    u32 temp_a1;
    u32 temp_a2;
    u32 temp_v1;
    u32 var_a3;
    var_a3 = 0;
    temp_t1 = *((u16 *) (((u8 *) arg0) + 2));
    temp_a1 = temp_t1 & 0xFF;
    temp_a2 = (*((s32 *) (((u8 *) arg0) + 0xC))) * (*((s32 *) (((u8 *) arg0) + 0x10)));
    switch (temp_a1) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            var_a3 = temp_a2 * 2;
            break;
        case 6:
            var_a3 = temp_a2 * 4;
            break;
        case 3:
            if (temp_a1) {
            var_a3 = temp_a2;
            break;
        } else {
            var_a3 = temp_a2;
            break;
        }
    }
    temp_v1 = temp_t1 & 0x7F00;
    switch (temp_v1) {
        case 0x500:
            var_a3 = temp_a2 >> 1;
            break;
        case 0x600:
            var_a3 = temp_a2 >> 1;
            break;
        case 0x700:
        case 0x800:
            var_a3 = temp_a2;
            break;
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x18))) & 8) {
        var_a3 = (temp_a2 >> 2) + 0x800;
    }
    return var_a3;
}

u8 *thTexCodebookFind(u32 id) {
    u32 i;

    if (njTexMemList == 0) {
        return 0;
    }
    for (i = 0; i < njTexMemCount; i++) {
        if (njTexMemList[i].gbix == id) {
            return thTexCodebooks[i];
        }
    }
    return 0;
}

s32 thTexCodebookSave(u32 gbix, s32 codebook) {
    s32 entry;
    entry = (s32)thTexCodebookFind(gbix);
    if (entry != 0) {
        njMemCopy16(entry, codebook, 0x400);
    }
    return entry;
}

u8 *thTexReadCodebook(TexHeader *t, u8 *p, s32 *flag) {
    u8 *q = p;

    *flag = 0;
    switch ((u32)((t->format >> 16) & 0x7F00)) {
    case 0x300:
    case 0x400:
        *flag = thTexCodebookSave(t->a, (s32) p);
        if (*flag != 0) {
            q = p + 0x800;
        }
        break;
    case 0x1100:
        *flag = thTexCodebookSave(t->a, (s32) q);
        if (*flag != 0) {
            if (t->size == 0x840) {
                q += 0x80;
                break;
            }
            if (t->size == 0x900) {
                q += 0x200;
                break;
            }
            scePrintf(STR_003FE590, t->size, 0x840, 0x900, 0xC00);
        }
        break;
    case 0x1000:
        *flag = thTexCodebookSave(t->a, (s32) q);
        if (*flag != 0) {
            if (t->size == 0x840) {
                q += 0x80;
            } else if (t->size == 0x900) {
                q += 0x100;
            } else if (t->size == 0xC00) {
                q += 0x400;
            } else {
                scePrintf(STR_003FE590, t->size, 0x840, 0x900, 0xC00);
            }
        }
        break;
    }
    return q;
}
