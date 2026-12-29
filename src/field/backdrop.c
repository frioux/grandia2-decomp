/*
 * The backgrounds behind a map, drawn as large tiled pictures in several sizes,
 * and two strip wipes.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_parts.h"
#include "field_msg.h"
#include "field_screen.h"
#include "slots.h"
#include "field_chunk.h"
#include "field_heap.h"
#include "field_read.h"
#include "field_tex.h"

#define ALIGN4(x) (((x) & 3) ? ((x) & 0xFFFFFFFC) + 4 : (x))

/* a picture behind the scene */
typedef struct {
    s16 unk0;
    s16 id;
    s8 kind;      /* BG_* */
    u8 flags;
    u8 pad6[2];
    f32 depth;
    f32 scale;
    f32 angle;    /* degrees */
    f32 pos[2];   /* its corner on the screen, before it is scaled and turned */
    u32 texIds[4];
    u32 chunks[4]; /* the addresses of the textures (TexChunk) in the block read from the disc */
} Bg; /* size 0x3C */

#define BG_LOADED 1 /* in flags: the textures are in memory */
#define BG_SHOWN  2

/* the sizes a picture comes in, by how it is cut into textures */
enum {
    BG_640x512,       /* 512 and 128 wide */
    BG_1536x512,      /* 1024 and 512 wide */
    BG_640x1536,      /* the same as 640 by 512, 1024 and 512 high */
    BG_1024x1024,     /* two of 1024 by 512 */
    BG_1024x512,      /* two of 512 by 512 */
    BG_640x1024,      /* 512 and 128 wide, twice 512 high */
    BG_1024x512_ONE,
    BG_1024x1024_ONE
};

typedef struct {
    s32 count;
    Bg entries[10];
} BgList;

/* a chunk of the file with the list of the pictures */
#define BG_CHUNK_LIST 0x44444742

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} BgVertex;

extern void *gFldBgHeapBlock;
extern BgList *gFldBgList;
extern s32 gFldBgFileSize;
extern FileChunkTable *gFldBgChunkList;
extern void *gFieldWorkBuffer;
extern s32 gFldBgDrawOn;
extern u8 gFldBgKindFrameCounts[]; /* the textures of each kind */
extern s32 gFldBgReadStep;
extern s32 gFldBgRead;

extern void TexMapIdAdd(u32 id);

Bg *FldBgGet(s32 index);
void FldBgDraw640x512(Bg *bg, void *unused);
void FldBgDraw1536x512(Bg *bg, void *unused);
void FldBgDraw640x1536(Bg *bg, void *unused);
void FldBgDraw1024x1024(Bg *bg, void *unused);
void FldBgDraw1024x512(Bg *bg, void *unused);
void FldBgDraw640x1024(Bg *bg, void *unused);
void FldBgDraw1024x512Single(Bg *bg, void *unused);
void FldBgDraw1024x1024Single(Bg *bg, void *unused);

#define VEC_SUFFIX Bg
#include "field_vec_funcs.h"

/* starts the background list at `table`; returns the address after it, 32-byte aligned */
u32 FldBgMemInit(s32 *table) {
    u32 next = 0;
    u32 end = (u32) table;

    do {
    } while (0); /* matching quirk: keeps the copy of `table`; an inline, another type, one variable fail */
    gFldBgList = (BgList *) end;
    end += sizeof(BgList);
    *table = 0;
    next = (end & 0x1F) ? (end & ~0x1F) + 0x20 : end;
    gFldBgHeapBlock = NULL;
    return next;
}

void FldBgReset(void) {
    Bg *bg;
    s32 count;
    s32 i;
    s32 j;

    count = gFldBgList->count;
    for (i = 0; i < count; i++) {
        bg = FldBgGet(i);
        if (bg->flags & BG_LOADED) {
            for (j = 0; j < 4; j++) {
                if (bg->texIds[j] != 0) {
                    (*(void (**)(u32))njReleaseTextureNumGSlot)(bg->texIds[j]);
                }
            }
        }
        bg->flags = BG_SHOWN;
        bg->scale = 1.0f;
        bg->kind = 0;
        bg->depth = 0;
        bg->id = 0;
        for (j = 1; j >= 0; j--) {
            bg->pos[j] = 0;
        }
        /* clears three of the four textures; leaving the last looks unintended */
        for (j = 2; j >= 0; j--) {
            bg->texIds[j] = 0;
        }
        for (j = 2; j >= 0; j--) {
            bg->chunks[j] = 0;
        }
    }
    {
        void *block = gFldBgHeapBlock;

        gFldBgList->count = 0;
        if (block != NULL) {
            FieldHeapFree(block);
            gFldBgHeapBlock = NULL;
        }
    }
}

s32 FldBgGetCount(void) {
    return gFldBgList->count;
}

Bg *FldBgGet(s32 index) {
    BgList *list = gFldBgList;
    s32 count = list->count;

    if (index < 0 || index >= count) {
        return NULL;
    }
    return &list->entries[index];
}

Bg *FldBgFindById(s32 id) {
    BgList *list = gFldBgList;
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        Bg *bg = &list->entries[i];

        if (bg->id == id) {
            return bg;
        }
    }
    return NULL;
}

void FldBgLoadTextures(s32 id) {
    Bg *bg;
    TexChunk *file;
    TexChunk *unpacked;
    s32 count;
    s32 i;
    s32 j;

    count = gFldBgList->count;
    for (i = 0; i < count; i++) {
        bg = FldBgGet(i);
        if (!(bg->flags & BG_LOADED) && bg->id == id) {
            for (j = 0; j < 4; j++) {
                if (bg->texIds[j] != 0) {
                    file = (TexChunk *) bg->chunks[j];
                    if (file->tag == TEX_CHUNK_PACKED) {
                        unpacked = memAlloc(file->id);
                        sysLzExpand(unpacked, file + 1);
                        TexMapIdAdd(unpacked->id);
                        TexEntryLoad(unpacked);
                        memFree(unpacked);
                    } else {
                        TexEntryLoad(file);
                    }
                    TexEntryFindOrDefault(bg->texIds[j])->refs++;
                }
            }
            bg->flags |= BG_LOADED;
            break;
        }
    }
}

static inline void BgClearFlags(Bg *bg, s32 flags) {
    bg->flags &= ~flags;
}

void FldBgReleaseTextures(s32 id) {
    s32 count = gFldBgList->count;
    s32 i;
    s32 j;
    Bg *bg;

    for (i = 0; i < count; i++) {
        bg = FldBgGet(i);
        if ((bg->flags & BG_LOADED) && bg->id == id) {
            for (j = 0; j < 4; j++) {
                if (bg->texIds[j] != 0) {
                    (*(void (**)(u32))njReleaseTextureNumGSlot)(bg->texIds[j]);
                }
            }
            BgClearFlags(bg, BG_LOADED);
            break;
        }
    }
}

/* takes the list of the pictures from the file, and where the textures of each are */
void FldBgLoadData(void *file) {
    FileChunkEntry *chunk;
    Bg *bg;
    s32 *data;
    s32 chunks;
    s32 count;
    s32 total;
    s32 i;
    s32 word;
    s32 j;
    u32 at;

    gFldBgDrawOn = 1;
    gFldBgHeapBlock = file;
    gFldBgChunkList = gFieldWorkBuffer;
    FileChunkParse(file, gFldBgFileSize, gFldBgChunkList);
    chunk = gFldBgChunkList->entries;
    chunks = gFldBgChunkList->count;
    while (chunks > 0) {
        if (chunk->id == BG_CHUNK_LIST) {
            data = chunk->data;
            count = *data++;
            gFldBgList->count = count;
            for (i = 0; i < count; i++) {
                bg = FldBgGet(i);
                word = *data++;
                bg->id = word;
                bg->kind = word >> 16;
                at = *data + (u32) file;
                at = ALIGN4(at);
                data++;
                total = gFldBgKindFrameCounts[bg->kind];
                for (j = 0; j < total;) {
                    bg->chunks[j] = at;
                    bg->texIds[j] = *data++;
                    bg->flags = BG_SHOWN;
                    bg->scale = 1.0f;
                    bg->depth = 1.0f;
                    bg->angle = 0.0f;
                    j++;
                    if (j >= total) {
                        break;
                    }
                    if (((TexChunk *) at)->tag == TEX_CHUNK_PACKED) {
                        at = at + ((TexChunk *) at)->size + 8;
                        at = ALIGN4(at);
                    } else if (((TexChunk *) at)->tag == TEX_CHUNK_GBIX) {
                        /* two chunks: the number and the texture */
                        at = at + ((TexChunk *) at)->size + 8;
                        at = at + ((TexChunk *) at)->size + 8;
                    }
                }
                data += 4 - total;
                for (j = total; j < 4; j++) {
                    bg->texIds[j] = 0;
                }
            }
            break;
        }
    }
}

/* reads the map's pictures, a step a frame; 1 when done */
s32 FldBgReadFile(void) {
    switch (gFldBgReadStep) {
    case 0:
        gFldBgRead = FieldReadStart(0x81, 8, FieldHeapAlloc);
        gFldBgReadStep++;
        break;
    case 1:
        if (FieldReadState(gFldBgRead) == FIELD_READ_DONE) {
            if (FieldReadSectors(gFldBgRead) != 0) {
                FldBgLoadData(FieldReadData(gFldBgRead));
            }
            gFldBgReadStep = 0;
            FieldReadFree(gFldBgRead);
            return 1;
        }
        break;
    }
    return 0;
}

void FldBgDraw(void) {
    s32 count = gFldBgList->count;
    s32 i;
    Bg *bg;

    if (gFldBgDrawOn != 0) {
        for (i = 0; i < count; i++) {
            bg = FldBgGet(i);
            if ((bg->flags & BG_LOADED) && (bg->flags & BG_SHOWN)) {
                switch (bg->kind) {
                case BG_640x512:
                    FldBgDraw640x512(bg, bg);
                    break;
                case BG_1536x512:
                    FldBgDraw1536x512(bg, bg);
                    break;
                case BG_640x1536:
                    FldBgDraw640x1536(bg, bg);
                    break;
                case BG_1024x1024:
                    FldBgDraw1024x1024(bg, bg);
                    break;
                case BG_1024x512:
                    FldBgDraw1024x512(bg, bg);
                    break;
                case BG_640x1024:
                    FldBgDraw640x1024(bg, bg);
                    break;
                case BG_1024x512_ONE:
                    FldBgDraw1024x512Single(bg, bg);
                    break;
                case BG_1024x1024_ONE:
                    FldBgDraw1024x1024Single(bg, bg);
                    break;
                }
            }
        }
    }
}

/* writes one corner at p; a macro, since an inline function does not match */
#define PUT_VERTEX(x, y, t)  \
    *p++ = x;                \
    *p++ = y;                \
    *p++ = q;                \
    *p++ = s;                \
    *p++ = t;                \
    *(s32 *) p = color;      \
    p++

void FldBgDraw640x512(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    wide = 512.0f;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + 1.0f);
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    bottom = y + 512.0f;
    y = top;
    s = 0.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, bottom, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 8; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw1536x512(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    left = x;
    top = y;
    wide = 1024.0f;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + 1.0f);
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    x = left + 1024.0f;
    wide = 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, bottom, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 8; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw640x1536(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    BgVertex *third;
    BgVertex *fourth;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    wide = 512.0f;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 1024.0f, t0 + 1.0f);
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    bottom = y + 1024.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, bottom, t0 + t1);
        x += wide;
        s += t1;
    }
    third = (BgVertex *) p;
    wide = 512.0f;
    x = left;
    y = top + 1024.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + t1);
        x += wide;
        s += t1;
    }
    fourth = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    y = top + 1024.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 16; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    njDrawTexture(third, 4, bg->texIds[2], 0);
    njDrawTexture(fourth, 4, bg->texIds[3], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw1024x1024(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    f32 *p;
    f32 angle = 0.0f;
    f32 scale;
    f32 left;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    x = bg->pos[0];
    x -= cx;
    py = bg->pos[1];
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    wide = 1024.0f;
    left = x;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + 1.0f);
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 1024.0f;
    x = left + 0.0f;
    y += 512.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 8; i++) {
        x = *p++;
        py = *p--;
        x *= scale;
        py *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = x * cosine + py * -sine + cx;
        ny = x * sine + py * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw1024x512(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + 1.0f);
        x += 512.0f;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 512.0f;
    x = left + 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, bottom, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 8; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw640x1024(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    BgVertex *third;
    BgVertex *fourth;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 wide;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    left = x;
    top = y;
    wide = 512.0f;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + 1.0f);
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, bottom, t0 + t1);
        x += wide;
        s += t1;
    }
    third = (BgVertex *) p;
    x = left;
    y = top + 512.0f;
    wide = 512.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + t1);
        x += wide;
        s += t1;
    }
    fourth = (BgVertex *) p;
    wide = 128.0f;
    y = top + 512.0f;
    x = left + 512.0f;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, t0 + t1);
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 16; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    njDrawTexture(second, 4, bg->texIds[1], 0);
    njDrawTexture(third, 4, bg->texIds[2], 0);
    njDrawTexture(fourth, 4, bg->texIds[3], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw1024x512Single(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    py = bg->pos[1];
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 512.0f, 1.0f);
        x += 1024.0f;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 4; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}

void FldBgDraw1024x1024Single(Bg *bg, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->pos[0];
    x = px - cx;
    y = bg->pos[1];
    y -= cy;
    angle = bg->angle;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    njTextureClamp(1);
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        PUT_VERTEX(x, y, t0);
        PUT_VERTEX(x, y + 1024.0f, 1.0f);
        x += 1024.0f;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 4; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njDrawTexture(verts, 4, bg->texIds[0], 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    njTextureClamp(0);
}
