/* score 195: register numbers; the disc keeps the pool count in a register more than we do. */
#include "common.h"

typedef struct  {
    s32 key;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;
extern E thModelCache[500];
extern volatile s32 thModelCacheCount;
extern char D_003FDB70[];
extern char D_003FDB90[];
extern void scePrintf();

E *thModelCacheGet(s32 key) {
    E *e = thModelCache;
    E *empty = 0;
    s32 used = 0;
    s32 i = 0;
    s32 count;
    for (; i < 500; i++, e++) {
        if (e->flags & 1) {
            if ((e->key == key) && (!(e->flags & 0x20))) {
                e->flags = (e->flags | 2) & (~4);
                e->age = 0;
                return e;
            }
            used++;
        } else
            if (empty == 0) {
            empty = e;
        }
        if ((used >= thModelCacheCount) && (empty != 0)) {
            break;
        }
    }
    {
        const char *msg;
        count = thModelCacheCount;
        if (count >= 500) {
            msg = D_003FDB70;
        } else
            if (empty != 0) {
            empty->flags = 7;
            empty->age = 0;
            empty->unk10 = 0;
            empty->unk4 = 0;
            thModelCacheCount = count + 1;
            empty->key = key;
            empty->unk8 = 0;
            return empty;
        } else {
            msg = D_003FDB90;
        }
        scePrintf(msg, count);
        return 0;
    }
}
