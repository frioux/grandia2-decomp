#include "common.h"

extern void memset(s32 *, s32, s32);
extern s32 D_401B20[];
extern s32 D_401E20;

void func_002520A8(void) {
    memset(&D_401E20, 0, 0x83C0);
    memset(D_401B20, 0, 0x300);
}

typedef struct {
    s32 words[15];
} Info;

typedef struct {
    u8 unk0[0x10];
    Info *info;
} Node;

typedef struct {
    Node *node;
} Disc;

typedef struct {
    s32 unk0;
    s32 size;
    s32 unk8;
    s32 count;
    u8 unk10[8];
    char name[0x20];
    Disc *file;
    Info info;
    void *arc;
} Entry;

extern Entry D_00401E20[];
extern s32 D_002E6518;
extern void func_002520A8(void);
extern void func_0025F000(void *);
extern void *func_0025F090(s32);
extern char *strcpy(char *, const char *);
extern Disc *func_00255330(const char *, s32);
extern s32 func_00255538(Disc *, s32, void *);
extern void func_00254D90(Disc *);
extern void *memcpy(void *, const void *, u32);

/* Load an archive's table of contents. */
s32 func_002520E0(s32 n, const char *name, s32 unused, s32 count) {
    u8 *buffer;

    if (D_002E6518 != 0) {
        func_002520A8();
        D_002E6518 = 0;
    }
    if (D_00401E20[n].arc != 0) {
        func_0025F000(D_00401E20[n].arc);
    }
    strcpy(D_00401E20[n].name, name);
    D_00401E20[n].file = func_00255330(name, 0);
    if (D_00401E20[n].file == 0) {
        return -1;
    }
    D_00401E20[n].size = count * 8 + 0x10;
    buffer = func_0025F090(((count * 8 + 0x80F) >> 11 << 11) + 0x800);
    if (func_00255538(D_00401E20[n].file, (D_00401E20[n].size + 0x7FF) >> 11, buffer) != 0) {
        func_0025F000(buffer);
        func_00254D90(D_00401E20[n].file);
        return -1;
    }
    {
        Info *info = &D_00401E20[n].info;
        *info = *D_00401E20[n].file->node->info;
    }
    func_00254D90(D_00401E20[n].file);
    D_00401E20[n].arc = func_0025F090(D_00401E20[n].size);
    memcpy(D_00401E20[n].arc, buffer, D_00401E20[n].size);
    func_0025F000(buffer);
    D_00401E20[n].count = count;
    return 0;
}

typedef struct  {
    s32 w[15];
} FileInfo;
typedef struct  {
    u8 unk0[0x10];
    FileInfo *info;
} FileDir;
typedef struct  {
    FileDir *dir;
    u8 unk4[8];
    s32 size;
} FileEntry;
typedef struct  {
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
typedef struct  {
    char name[0x20];
    FileEntry *entry;
    FileInfo info;
    u8 unk60[0x1C];
} FileRecord;
#define SLOTS ((StreamSlot *) D_401B20)
extern FileRecord D_401E38[];

StreamSlot *func_002522D8(const char *name) {
    StreamSlot *slot = SLOTS;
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
        FileEntry *f = (FileEntry *) func_00255330(D_401E38[id].name, 0);
        FileEntry **e = &D_401E38[id].entry;
        *e = f;
        do {
            if (f != 0) {
                *(&D_401E38[id].info) = *(*e)->dir->info;
                slot->used = 1;
                slot->unk1 = 0;
                slot->entry = *e;
                slot->size = slot->entry->size;
                slot->id = id;
                slot->unk18 = 0;
                slot->sectors = (slot->size + 0x7FF) >> 11;
                return slot;
            }
        }
        while (0);
    }
    return 0;
}
