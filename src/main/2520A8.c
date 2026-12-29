#include "common.h"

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

extern Entry gAfsPartitions[];

extern void memset(s32 *, s32, s32);
extern s32 gAfsHandles[];

void afsReset(void) {
    memset((s32 *)gAfsPartitions, 0, 0x83C0);
    memset(gAfsHandles, 0, 0x300);
}

extern s32 gAfsNeedsReset;
extern void afsReset(void);
extern void memFree(void *);
extern void *memAlloc(s32);
extern char *strcpy(char *, const char *);
extern Disc *gdFsOpen(const char *, s32);
extern s32 gdFsRead(Disc *, s32, void *);
extern void gdFsClose(Disc *);
extern void *memcpy(void *, const void *, u32);

/* Load an archive's table of contents. */
s32 afsLoadPartition(s32 n, const char *name, s32 unused, s32 count) {
    u8 *buffer;

    if (gAfsNeedsReset != 0) {
        afsReset();
        gAfsNeedsReset = 0;
    }
    if (gAfsPartitions[n].arc != 0) {
        memFree(gAfsPartitions[n].arc);
    }
    strcpy(gAfsPartitions[n].name, name);
    gAfsPartitions[n].file = gdFsOpen(name, 0);
    if (gAfsPartitions[n].file == 0) {
        return -1;
    }
    gAfsPartitions[n].size = count * 8 + 0x10;
    buffer = memAlloc(((count * 8 + 0x80F) >> 11 << 11) + 0x800);
    if (gdFsRead(gAfsPartitions[n].file, (gAfsPartitions[n].size + 0x7FF) >> 11, buffer) != 0) {
        memFree(buffer);
        gdFsClose(gAfsPartitions[n].file);
        return -1;
    }
    {
        Info *info = &gAfsPartitions[n].info;
        *info = *gAfsPartitions[n].file->node->info;
    }
    gdFsClose(gAfsPartitions[n].file);
    gAfsPartitions[n].arc = memAlloc(gAfsPartitions[n].size);
    memcpy(gAfsPartitions[n].arc, buffer, gAfsPartitions[n].size);
    memFree(buffer);
    gAfsPartitions[n].count = count;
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
#define SLOTS ((StreamSlot *) gAfsHandles)
extern FileRecord D_401E38[];

StreamSlot *afsOpenByName(const char *name) {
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
        FileEntry *f = (FileEntry *) gdFsOpen(D_401E38[id].name, 0);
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
