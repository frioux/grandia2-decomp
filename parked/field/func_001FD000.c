/* the map list builder: the toupper result is copied to a0 on the disc and name[4] is loaded there too. */
#include "common.h"

typedef struct {
    u8 pad0[0xA];
    s8 name[0x22];
} DirName; /* size 0x2C */

typedef struct {
    s32 count;
    s32 unk4[3];
    DirName entries[1];
} DirList;

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

static inline s32 HexValue(s32 c) {
    s32 digit = c - '0';

    if (c > '9') {
        digit = c - ('A' - 10);
    }
    return digit;
}

extern DirList *D_0023A350;
extern MapList *gFieldMapList;

void func_001FD000(void) {
    DirList *dir = D_0023A350;
    DirName *entries = dir->entries;
    s32 found = 0;
    s32 i;

    for (i = 0; i < dir->count; i++) {
        s8 *name = entries[i].name;

        if (name[0] != '.' && (*(s32 (**)(s32)) 0x1019A4)(name[0]) < 'G' && name[4] == '.') {
            s32 number = 0;
            s32 j;

            for (j = 0; j < 4; j++) {
                s32 c = (*(s32 (**)(s32)) 0x1019A4)(name[j]);
                s32 digit = c - '0';

                if (c > '9') {
                    digit = c - ('A' - 10);
                }
                number = (number << 4) + digit;
            }
            gFieldMapList->maps[found] = number;
            found++;
        }
    }
    gFieldMapList->count = found;
}
