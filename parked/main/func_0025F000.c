/* 110: the disc clears the key through a second pointer before storing the totals. */
#include "common.h"

typedef struct {
    s32 key;
    s32 size;
} E;
extern E D_0040DAD0[];
extern s32 D_002E6AFC;
extern s32 D_002E6B00;
extern void func_0029A410(s32);

void func_0025F000(s32 key) {
    s32 i;

    for (i = 0; i < 0x400; i++) {
        if (D_0040DAD0[i].key == key) {
            s32 size = D_0040DAD0[i].size;

            D_002E6AFC -= size;
            D_0040DAD0[i].key = 0;
            D_002E6B00 += size;
            break;
        }
    }
    func_0029A410(key);
}
