#include "common.h"

typedef struct {
    u8 d[0x24];
    u16 size;
    u8 pad[0x12];
} E;
extern s32 mcGetDiskInfo(const char *, E *);
extern s32 mcFindFile(const char *, const char *);
extern void *memset(void *, s32, u32);
extern s32 printf(const char *, ...);
extern char D_003FA8F8[], D_003FA908[];

s32 sysCheckCardSpace(const char *path) {
    E e;
    s32 r;

    memset(&e, 0, sizeof(e));
    r = mcGetDiskInfo(path, &e);
    if (r == -0xFD) {
        return 8;
    }
    if (r != 0) {
        return 0;
    }
    printf(D_003FA8F8, e.size >> 1);
    if (e.size >> 1 <= 0x40) {
        if (mcFindFile(path, D_003FA908) != 0) {
            goto found;
        }
    }
    return 8;
found:
    return path == 0 ? 1 : 2;
}
