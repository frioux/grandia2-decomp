#include "common.h"
#include "slots.h"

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

extern DirList *gFieldMapDir;
extern MapList *gFieldMapList;

/* Lists the maps found in the directory: files with names of four hex digits. */
void FieldMapListRead(void) {
    DirList *dir = gFieldMapDir;
    DirName *entries = dir->entries;
    s32 found = 0;
    s32 i;

    for (i = 0; i < dir->count; i++) {
        s8 *name = entries[i].name;
        s32 c = name[0];

        if (c != '.' && toupper(c) < 'G' && (c = name[4]) == '.') {
            s32 number = 0;
            s32 j;

            for (j = 0; j < 4; j++) {
                s32 digit;

                c = toupper(name[j]);
                if (c > '9') {
                    digit = c - ('A' - 10);
                } else {
                    digit = c - '0';
                }
                number = (number << 4) + digit;
            }
            gFieldMapList->maps[found] = number;
            found++;
        }
    }
    gFieldMapList->count = found;
}
