/* score 950, 64 rows differ: 492 bytes against the disc's 488. */
#include "common.h"

typedef struct {
    s32 pos;
    s32 size;
    s32 flags;
    s32 used;
} B;
extern B D_00B322A8[];
extern s32 D_00B37A28;
extern s32 func_00269CB8(s32, s32 *, B **, B **);
extern void func_002A6A80(const char *, ...);
extern char D_003FDD18[], D_003FDD58[], D_003FDD78[], D_003FDDA0[];

s32 func_00269D98(s32 size) {
    s32 total;
    B *found;
    B *unused;
    s32 index;
    s32 old;
    s32 rest;

    index = func_00269CB8(size, &total, &found, &unused);
    if (found == 0) {
        func_002A6A80(D_003FDD18, total, size);
        return 0;
    }
    old = found->size;
    if (old != size) {
        if (old != 0x200 && unused != 0) {
            if (size < 0x200) {
                found->used = 0x200 - size;
                found->size = 0x200;
                rest = old - 0x200;
                found->flags |= 4;
            } else {
                found->size = size;
                rest = old - size;
                found->used = 0;
                found->flags &= ~4;
            }
            if (rest >= 0x200) {
                unused->size = rest;
                unused->flags = 2;
                unused->pos = found->pos + found->size;
                unused->used = 0;
            } else {
                found->size += rest;
                found->used += rest;
                if (found->used != 0) {
                    found->flags |= 4;
                }
                if (rest < 0) {
                    func_002A6A80(D_003FDD58);
                    func_002A6A80(D_003FDD78, old, size, found->pos, found->size, found->used, found->flags, unused->size, unused->used, unused->flags);
                }
            }
        } else {
            found->flags |= 4;
            found->used = found->size - size;
        }
    } else {
        found->used = 0;
        found->flags &= ~4;
    }
    found->flags |= 1;
    D_00B37A28++;
    if (found->pos >= (s32)D_00B322A8) {
        func_002A6A80(D_003FDDA0, index);
    }
    return index;
}

