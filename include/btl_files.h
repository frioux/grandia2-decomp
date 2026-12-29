/* The battle's data files: reading them (src/battle/archive.c) and taking
 * their entries apart. */
#ifndef BTL_FILES_H
#define BTL_FILES_H

#include "common.h"

extern void ArchiveOpen(char *name, s32 files);
extern void *ArchiveRead(s32 archive, s32 entry, void *buffer);
extern void *ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(void *pack, s32 index);
extern void *PackEntryCopy(void *pack, s32 index);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlTexListLoadPack(void *pack, void *textures);
extern void *BattleAlloc(s32 size);

/* what a file is read into while the battle loads */
extern void *btlWorkBuffer;

/* a texture list of the Ninja library */
typedef struct {
    void *names;
    u32 count;
} BtlTexList;

#endif
