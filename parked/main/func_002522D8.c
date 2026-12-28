/* score 1030: the addresses of the record's name, entry and info are formed differently. */
#include "common.h"

typedef struct {
    s32 w[15];
} FileInfo;

typedef struct {
    u8 unk0[0x10];
    FileInfo *info;
} FileDir;

typedef struct {
    FileDir *dir;
    u8 unk4[8];
    s32 size;
} FileEntry;

typedef struct {
    s8 used;
    s8 unk1;
    u8 unk2[0xA];
    s32 id;
    s32 sectors;
    s32 size;
    s32 unk18;
    u8 unk1C[0xC];
    FileEntry *entry;
    u8 unk2C[4];
} StreamSlot;

typedef struct {
    char name[0x20];
    FileEntry *entry;
    FileInfo info;
    u8 unk60[0x1C];
} FileRecord;

extern StreamSlot D_401B20[];
extern FileRecord D_401E38[];
extern void strcpy(char *, const char *);
extern FileEntry *func_00255330(char *, s32);

StreamSlot *func_002522D8(const char *name) {
    StreamSlot *slot = D_401B20;
    s32 i;
    s32 id;

    for (i = 0; i < 16; i++, slot++) {
        if (!slot->used) {
            break;
        }
    }
    if (i >= 16) {
        while (1) {
        }
    }
    id = i + 0x100;
    strcpy(D_401E38[id].name, name);
    {
        FileEntry **e = &D_401E38[id].entry;
        FileInfo *info;

        *e = func_00255330(D_401E38[id].name, 0);
        if (*e == 0) {
            return 0;
        }
        info = &D_401E38[id].info;
        *info = *(*e)->dir->info;
        slot->used = 1;
        slot->unk1 = 0;
        slot->entry = *e;
    }
    slot->id = id;
    slot->size = slot->entry->size;
    slot->unk18 = 0;
    slot->sectors = (slot->size + 0x7FF) >> 11;
    return slot;
}
