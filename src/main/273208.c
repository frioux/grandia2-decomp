#include "common.h"

extern void njMemCopy16(s32, s32, s32);
extern s32 thTexCodebookFind();

s32 thTexCodebookSave(s32 arg0, s32 arg1) {
    s32 entry;
    entry = thTexCodebookFind();
    if (entry != 0) {
        njMemCopy16(entry, arg1, 0x400);
    }
    return entry;
}

typedef struct {
    s32 a;
    s32 unk4[5];
    u32 format;
    s32 unk1C[4];
    s32 size;
} T;
extern void scePrintf(const char *, s32, s32, s32, s32);
extern char D_003FE590[];

u8 *thTexReadCodebook(T *t, u8 *p, s32 *flag) {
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
            scePrintf(D_003FE590, t->size, 0x840, 0x900, 0xC00);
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
                scePrintf(D_003FE590, t->size, 0x840, 0x900, 0xC00);
            }
        }
        break;
    }
    return q;
}
