/*
 * The textures in memory, and the lists models find theirs through. The layouts
 * are Ninja's: NJS_TEXMEMLIST, NJS_TEXNAME and NJS_TEXLIST.
 */
#ifndef FIELD_TEX_H
#define FIELD_TEX_H

#include "common.h"

#define TEX_ID_NONE    0xFFFFFFFF /* of an entry without a texture */
#define TEX_ID_DEFAULT 0x1000     /* the texture shown for one that is missing */

#define TEX_REFS_PINNED 0x1000 /* in refs, while TexMapIdsRelease is to leave it */

typedef struct {
    s32 type;
    s32 depth;
    s32 format;
    s32 width;
    s32 height;
    s32 size;
    s32 flags;
    s32 surface;
    s32 palette;
    s32 pixels;
} TexSurface;

/* one texture in memory */
typedef struct {
    u32 id;      /* its global index */
    u32 bank;
    s32 tspParam;
    s32 texParam;
    s32 address; /* set to 2 by the loader: this port keeps no address here */
    s32 surfaceAddress;
    TexSurface surface;
    u16 refs;    /* the models' lists that name it */
    u16 dummy;
} TexEntry;

/* one line of a model's list */
typedef struct {
    void *name;
    s32 attr;
    TexEntry *tex;
} TexSlot;

typedef struct {
    TexSlot *slots;
    s32 count;
} TexList;

/* a list of global indices, as the files have it */
typedef struct {
    u32 count;
    u32 ids[1];
} TexIds;

/* a chunk of a file of textures; the pixels follow */
typedef struct {
    u32 tag;
    u32 size; /* of what follows the first two words */
    u32 id;   /* the global index; the unpacked size with TEX_CHUNK_PACKED */
} TexChunk;

#define TEX_CHUNK_GBIX   0x58494247 /* "GBIX": a texture */
#define TEX_CHUNK_PACKED 0x4332364C /* one packed by the main program's packer */

/* the library's table of textures, through the main program's pointers */
#define gTexEntries (**(TexEntry ***)0x1020BC)
#define gTexEntryCount (**(s32 **)0x1020C0)

TexList *TexListCreate(TexIds *ids);
void TexListRelease(TexList *list);
s32 TexEntryLoad(void *data);
TexEntry *TexEntryFind(u32 id);
TexEntry *TexEntryFindOrDefault(u32 id);
void TexEntryClear(TexEntry *entry);

#endif
