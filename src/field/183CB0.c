#include "common.h"
#include "field_debug.h"

typedef struct {
    char *name;
    s32 value;
} Entry;

typedef struct {
    s32 count;
    Entry entry[1];
} List;

extern List D_0023A440;

void DebugMem2Page(void) {
    s32 i;
    s32 count;
    Entry *e;

    DebugPuts(0xA0002, STR_0023DA98);
    count = D_0023A440.count;
    e = D_0023A440.entry;
    for (i = 0; i < count && e->name != 0; i++, e++) {
        DebugPrintf((i + 5) | 0x20000, STR_0023DAA0, e->name);
        DebugPrintf((i + 5) | 0x110000, STR_0023DAB0, e->value);
    }
}

typedef struct {
    u8 pad0[8];
    u8 kind; /* 2 for a directory */
    u8 pad9;
    char name[0x22];
} ListEntry;

extern s32 D_00236B18; /* line */
extern s32 D_00236B1C;
extern s32 D_00236B20; /* listing loaded */
extern void *D_00245A30;
extern s32 *D_00245A34; /* entry count */
extern ListEntry *D_00245A38;
extern s32 D_00245A3C;
extern s32 D_245A40[];

static __inline__ s32 EntryCount(void) {
    return *D_00245A34;
}

static __inline__ void UseListing(void) {
    s32 *header = D_245A40;

    D_00245A34 = header;
    D_00245A38 = (ListEntry *)(header + 4);
}

/* "File MODE": browses the directories of the disc */
void DebugFileModePage(void) {
    s32 i;
    s32 count;
    if (D_00236B20 != 1) {
        D_00245A30 = (*((void *(**)(void *, s32)) 0x10030C))(D_245A40, 0x40);
        (*((void (**)(char *, void *)) 0x10037C))(STR_0023DAC0, D_00245A30);
        (*((s32 (**)(void *)) 0x1003A4))(D_00245A30);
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
                    (*((s32 (**)(void *)) 0x1003A4))(D_00245A30);
                }
                while (0);
                UseListing();
            }
        }
        if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 0x40)) {
            (*((void (**)(char *, void *)) 0x10037C))(STR_0023DAC8, D_00245A30);
            (*((s32 (**)(void *)) 0x1003A4))(D_00245A30);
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
