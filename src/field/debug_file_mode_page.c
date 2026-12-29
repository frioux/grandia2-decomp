/*
 * The second debug memory page and the file mode page.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    char *name;
    s32 value;
} Entry;

typedef struct {
    s32 count;
    Entry entry[1];
} List;

typedef struct {
    u8 pad0[8];
    u8 kind; /* 2 for a directory */
    u8 pad9;
    char name[0x22];
} ListEntry;

extern List gFieldHeapList;
extern s32 gDebugFileCursor; /* line */
extern s32 D_00236B1C;
extern s32 gDebugFileListLoaded; /* listing loaded */
extern void *gDebugFileDirRecords;
extern s32 *gDebugFileEntryCount; /* entry count */
extern ListEntry *gDebugFileEntries;
extern s32 gDebugFileCount;
extern s32 D_245A40[];

void DebugMem2Page(void) {
    s32 i;
    s32 count;
    Entry *e;

    DebugPuts(0xA0002, STR_0023DA98);
    count = gFieldHeapList.count;
    e = gFieldHeapList.entry;
    for (i = 0; i < count && e->name != 0; i++, e++) {
        DebugPrintf((i + 5) | 0x20000, STR_0023DAA0, e->name);
        DebugPrintf((i + 5) | 0x110000, STR_0023DAB0, e->value);
    }
}

static __inline__ s32 EntryCount(void) {
    return *gDebugFileEntryCount;
}

static __inline__ void UseListing(void) {
    s32 *header = D_245A40;

    gDebugFileEntryCount = header;
    gDebugFileEntries = (ListEntry *)(header + 4);
}

/* "File MODE": browses the directories of the disc */
void DebugFileModePage(void) {
    s32 i;
    s32 count;
    if (gDebugFileListLoaded != 1) {
        gDebugFileDirRecords = (*((void *(**)(void *, s32)) gdFsCreateDirhnSlot))(D_245A40, 0x40);
        gdFsLoadDir(STR_0023DAC0, gDebugFileDirRecords);
        (*((s32 (**)(void *)) gdFsSetDirSlot))(gDebugFileDirRecords);
        UseListing();
        gDebugFileListLoaded = 1;
        D_00236B1C = 1;
    }
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugFileCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugFileCursor += 1;
        }
        count = EntryCount();
        if (gDebugFileCursor > count) {
            gDebugFileCursor = 0;
        }
        if (gDebugFileCursor < 0) {
            gDebugFileCursor = count;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugFileCount = gDebugFileCursor;
            if ((count >= gDebugFileCursor) && (gDebugFileEntries[gDebugFileCursor].kind != 0)) {
                gdFsLoadDir(gDebugFileEntries[gDebugFileCursor].name, gDebugFileDirRecords);
                (*((s32 (**)(void *)) gdFsSetDirSlot))(gDebugFileDirRecords);
                UseListing();
            }
        }
        if ((gFieldPad->held & PAD_Y) && (gFieldPad->pressed & PAD_LEFT)) {
            gdFsLoadDir(STR_0023DAC8, gDebugFileDirRecords);
            (*((s32 (**)(void *)) gdFsSetDirSlot))(gDebugFileDirRecords);
            UseListing();
        }
    }
    njPrintC((gDebugFileCursor + 3) | 0x10000, STR_0023DAD0);
    gDebugFileCount = EntryCount();
    njPrintC(0x20002, STR_0023DAD8);
    for (i = 0; i < gDebugFileCount; i++) {
        if (gDebugFileEntries[i].kind == 2) {
            njPrint(((((i / 30) * 20) + 2) << 16) | ((i % 30) + 3), STR_0023DAE8, gDebugFileEntries[i].name);
        } else {
            njPrint(((((i / 30) * 20) + 2) << 16) | ((i % 30) + 3), STR_0023DAF0, gDebugFileEntries[i].name);
        }
    }
}
