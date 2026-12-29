#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;
extern E thModelCache[500];
extern void thModelCacheFree(E *);

void thModelCacheUpdate(void) {
    E *e = thModelCache;
    s32 i;

    for (i = 499; i >= 0; i--, e++) {
        if (e->flags & 1) {
            if (e->flags & 2) {
                if (e->flags & 0x20) {
                    thModelCacheFree(e);
                }
            } else {
                if (++e->age >= 3) {
                    thModelCacheFree(e);
                }
            }
            e->unk10 = 0;
            e->flags &= ~6;
        }
    }
}
