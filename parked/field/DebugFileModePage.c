/* parked (score 90): v0 and v1 are swapped where the listing pointers are set */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[8];
    u8 kind; /* 2 for a directory */
    u8 pad9;
    char name[0x22];
} Entry;

extern s32 D_00236B18; /* line */
extern s32 D_00236B1C;
extern s32 D_00236B20; /* listing loaded */
extern void *D_00245A30;
extern s32 *D_00245A34; /* entry count */
extern Entry *D_00245A38;
extern s32 D_00245A3C;
extern s32 D_245A40[];

static __inline__ s32 EntryCount(void) {
    return *D_00245A34;
}

static __inline__ void UseListing(void) {
    s32 *header = D_245A40;

    D_00245A34 = header;
    D_00245A38 = (Entry *)(header + 4);
}

/* "File MODE": browses the directories of the disc */
void DebugFileModePage(void) {
    s32 i;
    s32 count;
    if (D_00236B20 != 1) {
        D_00245A30 = (*((void *(**)(void *, s32)) 0x10030C))(D_245A40, 0x40);
        (*((void (**)(char *, void *)) 0x10037C))(STR_0023DAC0, D_00245A30);
        (*((void (**)(void *)) 0x1003A4))(D_00245A30);
        UseListing();
        D_00236B20 = 1;
        D_00236B1C = 1;
    }
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236B18 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236B18 += 1;
        }
        count = EntryCount();
        if (D_00236B18 > count) {
            D_00236B18 = 0;
        }
        if (D_00236B18 < 0) {
            D_00236B18 = count;
        }
        if (gFieldPad->pressed & 0x80) {
            D_00245A3C = D_00236B18;
            if ((count >= D_00236B18) && (D_00245A38[D_00236B18].kind != 0)) {
                (*((void (**)(char *, void *)) 0x10037C))(D_00245A38[D_00236B18].name, D_00245A30);
                do {
                    (*((void (**)(void *)) 0x1003A4))(D_00245A30);
                }
                while (0);
                UseListing();
            }
        }
        if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 0x40)) {
            (*((void (**)(char *, void *)) 0x10037C))(STR_0023DAC8, D_00245A30);
            (*((void (**)(void *)) 0x1003A4))(D_00245A30);
            UseListing();
        }
    }
    (*((void (**)(s32, const char *)) 0x100818))((D_00236B18 + 3) | 0x10000, STR_0023DAD0);
    D_00245A3C = EntryCount();
    (*((void (**)(s32, const char *)) 0x100818))(0x20002, STR_0023DAD8);
    for (i = 0; i < D_00245A3C; i++) {
        if (D_00245A38[i].kind == 2) {
            (*((void (**)(s32, const char *, ...)) 0x100810))(((((i / 30) * 20) + 2) << 16) | ((i % 30) + 3), STR_0023DAE8, D_00245A38[i].name);
        } else {
            (*((void (**)(s32, const char *, ...)) 0x100810))(((((i / 30) * 20) + 2) << 16) | ((i % 30) + 3), STR_0023DAF0, D_00245A38[i].name);
        }
    }
}
