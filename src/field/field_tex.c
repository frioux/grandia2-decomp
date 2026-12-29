/*
 * Textures: loading them from the files' chunks and releasing those of a map,
 * the lists models find theirs in, swapping one of a model's for another, and
 * the unpacker of the field's own files.
 */

#include "common.h"
#include "field_heap.h"
#include "field_mdlpool.h"
#include "field_parts.h"
#include "field_msg.h"
#include "field_tex.h"
#include "slots.h"

#define TEX_ENTRIES 0x200

/* codes for NoteLogAdd */
#define NOTE_TEX_FORMAT  0xA0000 /* could not set a texture's format */
#define NOTE_TEX_LOAD    0xA0001 /* could not load one */
#define NOTE_TEX_MISSING 0xA0002 /* a list names one that is not loaded */

/* in the texture number of a polygon list's NJD_CT_TID; the rest are flags */
#define TEXNUM_MASK 0x1FFF

/* what njLoadPvrHeader makes of a texture's header */
typedef struct {
    s32 format;
    s32 unused[3];
} PvrInfo;

/* a TexIds of small numbers, read by halves */
typedef struct {
    u32 count;
    struct {
        u16 id;
        u16 high;
    } entries[1];
} TexRemap;

extern TexEntry *gFieldTexList; /* the library's table */
extern TexIds gTexMapIdList;   /* the textures that go with the map */
extern void NoteLogAdd(s32 code, s32 arg);

void TexEntryClear(TexEntry *tex);

#define VEC_SUFFIX Tex
#include "field_vec_funcs.h"

void TexSystemInit(void *buffer) {
    gFieldTexList = FieldHeapAlloc(TEX_ENTRIES * sizeof(TexEntry));
    njInitTexture(gFieldTexList, TEX_ENTRIES);
    njInitTextureBuffer(buffer, 0x1000);
}

/* forgets the textures nothing uses */
void FieldTexListInit(void) {
    njGarbageTexture(gFieldTexList, TEX_ENTRIES);
}

/* sets the use count of the texture shown for missing ones */
void TexDefaultSetMark(s32 refs) {
    TexEntry *tex = TexEntryFind(TEX_ID_DEFAULT);

    if (tex != NULL) {
        tex->refs = refs;
    }
}

/* notes a texture as the map's: TexMapIdsRelease will release it */
void TexMapIdAdd(u32 id) {
    gTexMapIdList.ids[gTexMapIdList.count] = id;
    gTexMapIdList.count++;
}

/* releases the map's textures that no model's list names */
void TexMapIdsRelease(void) {
    s32 entries = gTexEntryCount;
    TexEntry *table = gTexEntries;
    s32 count = gTexMapIdList.count;
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        u32 id = gTexMapIdList.ids[i];

        for (j = 0; j < entries; j++) {
            TexEntry *tex = &table[j];

            if (tex->id == id && tex->refs == 0) {
                njReleaseTextureNum(tex);
                TexEntryClear(tex);
            }
        }
    }
    gTexMapIdList.count = 0;
    FieldTexListInit();
}

/* takes a texture out of the map's list */
s32 TexMapIdRemove(u32 id) {
    s32 count = gTexMapIdList.count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (gTexMapIdList.ids[i] == id) {
            gTexMapIdList.ids[i] = 0;
            return 0;
        }
    }
    return 0;
}

/* gives up a model's list, and its textures no other list names */
void TexListRelease(TexList *list) {
    TexSlot *slot;
    TexEntry *tex;
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        slot = &list->slots[i];
        tex = slot->tex;
        if (tex->refs >= 2) {
            tex->refs--;
        } else {
            TexMapIdRemove(tex->id);
            njReleaseTextureNum(tex);
            TexEntryClear(tex);
        }
    }
}

void TexEntryClear(TexEntry *tex) {
    TexSurface *surface = &tex->surface;

    surface->type = 0;
    tex->id = TEX_ID_NONE;
    tex->bank = TEX_ID_NONE;
    tex->tspParam = 0;
    tex->texParam = 0;
    surface->pixels = 0;
    tex->surfaceAddress = 0;
    surface->format = 0;
    surface->width = 0;
    surface->height = 0;
    surface->size = 0;
    surface->flags = 0;
    surface->surface = 0;
    surface->palette = 0;
    surface->depth = 0;
}

/* Loads a texture chunk, unless its texture is there already or the table is
 * full. */
s32 TexEntryLoad(void *data) {
    PvrInfo info;
    u32 head[4];
    TexEntry *tex;
    TexEntry *table;
    s32 *pixels;
    s32 *header;
    s32 full;
    s32 i;
    s32 count;

    pixels = njLoadPvrHeader(&info, head, data);
    if (pixels == NULL) {
        return 0;
    }
    if (head[0] > 0xFFFFFFEF) {
        return 0;
    }
    tex = gTexEntries;
    table = tex;
    count = gTexEntryCount;
    for (i = 0; i < count; i++) {
        if (tex->id == head[0]) {
            return 0;
        }
        tex++;
    }
    tex = table;
    full = 1;
    for (i = 0; i < count; i++) {
        if (tex->id == TEX_ID_NONE) {
            full = 0;
            break;
        }
        tex++;
    }
    if (full) {
        return 0;
    }
    tex->id = head[0];
    header = pixels - 2;
    /* textures of this version that want bit 15 of the format, by their numbers */
    if (head[0] == 0x0284FFDB || head[0] == 0x02C4FFFF || head[0] == 0x0384FFFF || head[0] == 0x0384FFFB ||
        head[0] == 0x0404FFFB || head[0] == 0x0404FFB6 || head[0] == 0x0404FFB7 || head[0] == 0x0404FFBC ||
        head[0] == 0x0504FFB3 || head[0] == 0x0504FFFE || head[0] == 0x0504FFDC || head[0] == 0x0544FFEB ||
        head[0] == 0x0544FFFC || head[0] == 0x0584FFE2 || head[0] == 0x0604FFFF || head[0] == 0x06C4FFB0 ||
        head[0] == 0x06C4FFFE || head[0] == 0x06C4FFE1 || head[0] == 0x0704FFDD || head[0] == 0x0784FFFD ||
        head[0] == 0x0804FFF3 || head[0] == 0x0804FFFF || head[0] == 0x0884FFFF || head[0] == 0x0904FFF6 ||
        head[0] == 0x0904FFEB || head[0] == 0x0904FFDC || head[0] == 0x0984FFE1 || head[0] == 0x0984FFED ||
        head[0] == 0x09C4FFC6 || head[0] == 0x09C4FFDB || head[0] == 0x09C4FFEC || head[0] == 0x09C4FFEF ||
        head[0] == 0x0A04FFD5 || head[0] == 0x0A04FFE7 || head[0] == 0x0A44FFF1 || head[0] == 0x0A44FFCC ||
        head[0] == 0x0D04FFF6) {
        *header |= 0x8000;
        info.format |= 0x8000;
    }
    if (thTexSlotSetFormat(tex, &info) == -1) {
        NoteLogAdd(NOTE_TEX_FORMAT, 0);
        TexEntryClear(tex);
        return 0;
    }
    if (njLoadTexturePartLow(tex, pixels, 0, tex->surface.size) == -1) {
        NoteLogAdd(NOTE_TEX_LOAD, 0);
        TexEntryClear(tex);
        return 0;
    }
    while (thTexLoadIsDone() != 1) {
    }
    func_0025D3F8(tex);
    {
        u32 id = head[0];

        tex->address = 2;
        tex->id = id;
        tex->dummy = 0;
        tex->refs = 0;
    }
    return 1;
}

/* loads the textures of a file for the map */
s32 TexChunksLoadFree(u8 *data, s32 size) {
    u8 *end = data + size;
    TexChunk *chunk;
    TexChunk *unpacked;

    while (data < end && (chunk = (TexChunk *) data, chunk->tag) != 0) {
        if (chunk->tag == TEX_CHUNK_GBIX) {
            TexEntryLoad(chunk);
            TexMapIdAdd(chunk->id);
        }
        if (((TexChunk *) data)->tag == TEX_CHUNK_PACKED) {
            unpacked = memAlloc(chunk->id);
            sysLzExpand(unpacked, chunk + 1);
            TexMapIdAdd(unpacked->id);
            TexEntryLoad(unpacked);
            memFree(unpacked);
        }
        data = data + ((TexChunk *) data)->size + 8;
    }
    return 1;
}

/* loads the textures of a file for good */
s32 TexChunksLoad(u8 *data, s32 size) {
    u8 *end = data + size;
    TexChunk *chunk;
    TexChunk *unpacked;

    while (data < end && (chunk = (TexChunk *) data, chunk->tag) != 0) {
        if (chunk->tag == TEX_CHUNK_GBIX) {
            TexEntryLoad(chunk);
        }
        if (((TexChunk *) data)->tag == TEX_CHUNK_PACKED) {
            unpacked = memAlloc(chunk->id);
            sysLzExpand(unpacked, chunk + 1);
            TexEntryLoad(unpacked);
            memFree(unpacked);
        }
        data = data + ((TexChunk *) data)->size + 8;
    }
    return 1;
}

/* makes a model's texture list, in the model pool, from global indices */
TexList *TexListCreate(TexIds *ids) {
    s32 count = ids->count;
    TexList *list = MdlPoolAllocTexSet();
    TexSlot *slots = MdlPoolAllocTexSlots(count);
    TexEntry *tex;
    s32 i;
    s32 unused[4];

    list->count = count;
    list->slots = slots;
    for (i = 0; i < count; i++) {
        tex = TexEntryFindOrDefault(ids->ids[i]);
        slots[i].tex = tex;
        tex->refs++;
    }
    return list;
}

/* the texture, or the one shown for a missing one */
TexEntry *TexEntryFindOrDefault(u32 id) {
    s32 count = gTexEntryCount;
    TexEntry *table = gTexEntries;
    TexEntry *tex = table;
    s32 i;

    for (i = 0; i < count; i++, tex++) {
        if (tex->id == id) {
            return tex;
        }
    }
    tex = table;
    NoteLogAdd(NOTE_TEX_MISSING, 0);
    for (i = 0; i < count; i++, tex++) {
        if (tex->id == TEX_ID_DEFAULT) {
            return tex;
        }
    }
    return NULL;
}

TexEntry *TexEntryFind(u32 id) {
    TexEntry *tex = gTexEntries;
    s32 count = gTexEntryCount;
    s32 i;

    for (i = 0; i < count; i++, tex++) {
        if (tex->id == id) {
            return tex;
        }
    }
    return NULL;
}

/* Turns the texture numbers in the polygon lists of a tree, which count the
 * file's own textures, into places in another list. */
void ChrModelRemapTextureIds(NJS_OBJECT *node, TexRemap *remap) {
    u16 id;
    s16 *p;
    s32 type;
    u16 value;
    u32 index;
    s32 head;

    /* matching quirk: with a plain while or for two registers are exchanged,
     * whatever the order and names of the u16 values */
    do {
        while (node != NULL) {
            if (node->model != NULL && (p = ((FieldNodeModel *) node->model)->plist) != NULL) {
                for (head = *p++; head != NJD_ENDOFF; head = *p++) {
                    type = head & 0xFF;
                    if (type >= NJD_TINYOFF) {
                        if (type < NJD_MATOFF) {
                            if (type == NJD_CT_TID) {
                                value = *(u16 *) p;
                                index = value & TEXNUM_MASK;
                                if (index < remap->count) {
                                    value &= 0xE000;
                                    *(u16 *) p = value;
                                    id = remap->entries[index].id;
                                    value |= id;
                                    *(u16 *) p = value;
                                }
                            }
                            p++;
                        } else {
                            if (type >= NJD_STRIPOFF) {
                                *(u16 *) (p - 1) |= 0x8000;
                            }
                            p += *p + 1;
                        }
                    }
                }
            }
            if (node->child != NULL) {
                ChrModelRemapTextureIds(node->child, remap);
            }
            node = node->sibling;
        }
    } while (0);
}

/* marks the first strip after a polygon list takes up the given texture */
void ChrModelMarkStrips(FieldNodeModel *model, s32 texture) {
    s16 *p;
    s32 found = 0;
    s32 type;

    if (model == NULL) {
        return;
    }
    p = model->plist;
    if (p == NULL) {
        return;
    }
    while ((type = *p++) != NJD_ENDOFF) {
        type &= 0xFF;
        if (type >= NJD_TINYOFF) {
            if (type < NJD_MATOFF) {
                if (type == NJD_CT_TID && (*(u16 *) p & TEXNUM_MASK) == texture) {
                    found = 1;
                }
                p++;
            } else if (type < NJD_STRIPOFF) {
                p += *p + 1;
            } else {
                if (found) {
                    *(p - 1) |= -0x8000;
                }
                return;
            }
        }
    }
}

/* the same for a tree */
void ChrModelMarkStripsWalk(FieldNode *node, s32 texture) {
top:
    if (!(node->flags & FIELD_NODE_BOUNDS) && node->command != 6) {
        if (!(node->state & FIELD_NODE_NO_DRAW)) {
            ChrModelMarkStrips(node->model, texture);
        }
    } else {
        if (node->state & FIELD_NODE_NO_DRAW) {
            return;
        }
        node = (FieldNode *) node->model;
        goto top;
    }
    if (!(node->state & FIELD_NODE_NO_CHILDREN) && node->child != NULL) {
        ChrModelMarkStripsWalk(node->child, texture);
    }
    if (node->next != NULL) {
        ChrModelMarkStripsWalk(node->next, texture);
    }
}

/* puts another texture in the place of one of the model's */
s32 ChrModelSwapTexture(ChrModel *model, u32 oldId, u32 newId) {
    TexList *list;
    TexSlot *slot;
    TexEntry *oldTex;
    TexEntry *newTex;
    s32 i;

    if (model != NULL) {
        list = model->texList;
        oldTex = TexEntryFindOrDefault(oldId);
        if (oldTex == NULL) {
            return 0;
        }
        for (i = 0; i < list->count; i++) {
            slot = &list->slots[i];
            if (slot->tex == oldTex) {
                newTex = TexEntryFindOrDefault(newId);
                if (newTex == NULL) {
                    return 0;
                }
                slot->tex = newTex;
                if (oldTex->refs != 0) {
                    oldTex->refs--;
                }
                newTex->refs++;
                ChrModelMarkStripsWalk(model->root, i);
                return 1;
            }
        }
    }
    return 0;
}

/* keeps the textures there are now, though no list names them */
void TexEntriesPin(void) {
    s32 count = gTexEntryCount;
    TexEntry *tex = gTexEntries;
    s32 i;

    for (i = 0; i < count; i++, tex++) {
        if (tex->id != TEX_ID_NONE && tex->refs == 0) {
            tex->refs = TEX_REFS_PINNED;
        }
    }
}

/* undoes TexEntriesPin */
void TexEntriesUnpin(void) {
    s32 count = gTexEntryCount;
    TexEntry *tex = gTexEntries;
    s32 i;

    for (i = 0; i < count; i++, tex++) {
        if (tex->id != TEX_ID_NONE && tex->refs == TEX_REFS_PINNED) {
            tex->refs = 0;
        }
    }
}

/* Unpacks: the size, then groups of eight, each after a byte that says which of
 * them are bytes and which a place behind and a length to copy from there. */
void FldDecompress(u8 *dst, u8 *src) {
    s32 size = (((src[0] << 24) | (src[1] << 16)) | (src[2] << 8)) | ((unsigned long long) src[3]);
    u8 *in = src + 4;
    u8 *start = dst;
    u8 *from;
    s32 bits = 0;
    s32 flags;
    s32 c;
    s32 n;
    while (dst < start + size) {
        if ((--bits) <= 0) {
            flags = *(in++);
            bits = 8;
        }
        c = *(in++);
        if (flags & 1) {
            n = (c & 3) + 2;
            from = (dst - (c >> 2)) - 1;
            do {
                *(dst++) = *(from++);
            }
            while ((--n) > 0);
        } else {
            *(dst++) = c;
        }
        flags >>= 1;
    }
}
