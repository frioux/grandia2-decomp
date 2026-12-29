/*
 * The backgrounds behind a map, drawn as large tiled pictures in several sizes,
 * and two strip wipes.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"

#define ALIGN4(x) (((x) & 3) ? ((x) & 0xFFFFFFFC) + 4 : (x))

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 state;
    u8 flags;
    u8 pad6[2];
    s32 unk8;
    f32 scale;
    u8 pad10[4];
    s32 unk14[2];
    s32 buffers[4];
    s32 unk2C[3];
} S21F540;

typedef struct  {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x38];
} S21F738;

typedef struct  {
    s32 count;
    S21F738 entries[1];
} S24950C;

typedef struct  {
    u32 magic;
    s32 unk4;
    s32 size;
} S21F778File;

typedef struct  {
    u8 pad0[2];
    s16 id;
    u8 pad4;
    u8 flags;
    u8 pad6[0x16];
    s32 models[4];
    S21F778File *files[4];
} S21F778;

typedef struct  {
    u8 pad0[0x40];
    u16 refs;
} S21F778Model;

typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S21F778Tex;

typedef struct  {
    u8 unk0[2];
    s16 id;
    u8 unk4;
    u8 flags;
    u8 pad6[0x16];
    s32 handles[4];
} S21F8C8;

typedef struct {
    u32 tag;
    s32 *data;
} FileChunk;

typedef struct {
    s32 count;
    FileChunk chunks[1];
} FileChunkList;

typedef struct {
    u8 pad0[2];
    s16 id;
    s8 kind;
    u8 state;
    u8 pad6[2];
    f32 scaleX;
    f32 scaleY;
    f32 unk10;
    u8 pad14[8];
    s32 durations[4];
    u32 frames[4];
} BgSprite;

typedef struct {
    u8 pad0[0x4];
    s8 unk4;
    u8 unk5;
} S21FCD0_temp_v0;

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} BgVertex;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
} BgPicture;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
    s32 texture2;
    s32 texture3;
} BgPicture2;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    u8 pad10[4];
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
} BgPicture3;

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} WipeVertex;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture;
} Wipe;

s32 FogIsOn(void);
extern void *gFldBgHeapBlock;
extern S24950C *gFldBgList;
extern void FieldHeapFree(void *);
extern void TexMapIdAdd(s32);
extern s32 TexEntryLoad(void *);
extern S21F778Model *TexEntryFindOrFree(s32);
extern s32 gFldBgFileSize;
extern FileChunkList *gFldBgChunkList;
extern void *gFieldWorkBuffer;
extern s32 gFldBgDrawOn;
extern u8 gFldBgKindFrameCounts[];
extern void FileChunkParse(s32, s32, FileChunkList *);
extern s32 gFldBgReadStep;
extern s32 gFldBgRead;
extern void *FieldHeapAlloc(s32);
extern u8 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern void *FieldReadData(s32);
extern void FieldReadFree(s32);
extern void MtxSinCos(s32, f32 *, f32 *);

void *FldBgGet(s32 arg0);
void FldBgDraw640x512(BgPicture *bg, void *unused);
void FldBgDraw1536x512(BgPicture *bg, void *unused);
void FldBgDraw640x1536(BgPicture2 *bg, void *unused);
void FldBgDraw1024x1024(BgPicture3 *bg, void *unused);
void FldBgDraw1024x512(BgPicture *bg, void *unused);
void FldBgDraw640x1024(BgPicture2 *bg, void *unused);
void FldBgDraw1024x512Single(Wipe *wipe, void *unused);
void FldBgDraw1024x1024Single(Wipe *wipe, void *unused);

s32 BgTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirBg(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirBg(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirBg(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirBg(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWBg(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleBg(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidBg(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulBg(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Bg(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyBg(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterBg(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeBg(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossBg(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotBg(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisBg(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

/* starts the background list at `table`; returns the address after it, 32-byte aligned */
u32 FldBgMemInit(s32 *table) {
    u32 next = 0;
    u32 end = (u32) table;

    do {
    } while (0); /* matching quirk */
    gFldBgList = (S24950C *) end;
    end += 0x25C;
    *table = 0;
    next = (end & 0x1F) ? (end & ~0x1F) + 0x20 : end;
    gFldBgHeapBlock = 0;
    return next;
}

void FldBgReset(void) {
    S21F540 *bg;
    s32 count;
    s32 i;
    s32 j;

    count = gFldBgList->count;
    for (i = 0; i < count; i++) {
        bg = FldBgGet(i);
        if (bg->flags & 1) {
            for (j = 0; j < 4; j++) {
                if (bg->buffers[j] != 0) {
                    (*(void (**)(s32))njReleaseTextureNumGSlot)(bg->buffers[j]);
                }
            }
        }
        bg->flags = 2;
        bg->scale = 1.0f;
        bg->state = 0;
        bg->unk8 = 0;
        bg->id = 0;
        for (j = 1; j >= 0; j--) {
            bg->unk14[j] = 0;
        }
        for (j = 2; j >= 0; j--) {
            bg->buffers[j] = 0;
        }
        for (j = 2; j >= 0; j--) {
            bg->unk2C[j] = 0;
        }
    }
    {
        void *block = gFldBgHeapBlock;

        gFldBgList->count = 0;
        if (block != 0) {
            FieldHeapFree(block);
            gFldBgHeapBlock = 0;
        }
    }
}

s32 FldBgGetCount(void) {
    return gFldBgList->count;
}

void *FldBgGet(s32 arg0) {
    s32 *temp_v1;
    s32 temp_new;
    temp_v1 = (s32 *) gFldBgList;
    temp_new = *temp_v1;
    if ((arg0 < 0) || (arg0 >= temp_new)) {
        return 0;
    }
    return (s32 *) (((u8 *) temp_v1) + ((arg0 * 0x3C) + 4));
}

S21F738 *FldBgFindById(s32 arg0) {
    S24950C *t = gFldBgList;
    s32 n = t->count;
    s32 i;

    for (i = 0; i < n; i++) {
        S21F738 *e = &t->entries[i];

        if (e->unk2 == arg0) {
            return e;
        }
    }
    return 0;
}

void FldBgLoadTextures(s32 id) {
    S21F778 *bg;
    S21F778File *file;
    S21F778Tex *tex;
    s32 count;
    s32 i;
    s32 j;
    void (**draw)(S21F778Tex *, void *);
    count = gFldBgList->count;
    for (i = 0; i < count; i++) {
        bg = FldBgGet(i);
        if ((!(bg->flags & 1)) && (bg->id == id)) {
            for (j = 0; j < 4; j++) {
                if (bg->models[j] != 0) {
                    file = bg->files[j];
                    if (file->magic == 0x4332364C) {
                        tex = (*((S21F778Tex *(**)(s32)) memAllocSlot))(file->size);
                        draw = (void (**)(S21F778Tex *, void *)) sysLzExpandSlot;
                        (*draw)(tex, file + 1);
                        TexMapIdAdd(tex->buffer);
                        TexEntryLoad(tex);
                        (*((void (**)(S21F778Tex *)) memFreeSlot))(tex);
                    } else {
                        TexEntryLoad(file);
                    }
                    TexEntryFindOrFree(bg->models[j])->refs++;
                }
            }
            bg->flags |= 1;
            break;
        }
    }
}

void FldBgReleaseTextures(s32 id) {
    s32 n = gFldBgList->count;
    s32 i = 0;
    s32 mask = -2;
    S21F8C8 *e;
    s32 *p;
    s32 j;
    s32 new_var2; /* matching quirk */
    while (i < n) {
        new_var2 = i++;
        e = (S21F8C8 *) FldBgGet(new_var2);
        if ((e->flags & 1) && (e->id == id)) {
            p = e->handles;
            for (j = 3; j >= 0; j--) {
                new_var2 = *p;
                if (new_var2 != 0) {
                    njReleaseTextureNumG();
                }
                p++;
            }
            e->flags &= *(&mask);
            break;
        }
    }
}

void FldBgLoadData(s32 base) {
    FileChunk *chunk;
    BgSprite *sprite;
    s32 *data;
    s32 chunks;
    s32 count;
    s32 total;
    s32 i;
    s32 word;
    s32 *p;
    s32 j;
    u32 at;

    gFldBgDrawOn = 1;
    gFldBgHeapBlock = base;
    gFldBgChunkList = gFieldWorkBuffer;
    FileChunkParse(base, gFldBgFileSize, gFldBgChunkList);
    chunk = gFldBgChunkList->chunks;
    chunks = gFldBgChunkList->count;
    while (chunks > 0) {
        if (chunk->tag == 0x44444742) {
            data = chunk->data;
            count = *data++;
            gFldBgList->count = count;
            for (i = 0; i < count; i++) {
                sprite = FldBgGet(i);
                word = *data++;
                sprite->id = word;
                sprite->kind = word >> 16;
                at = *data + base;
                at = ALIGN4(at);
                data++;
                total = gFldBgKindFrameCounts[sprite->kind];
                for (j = 0; j < total;) {
                    sprite->frames[j] = at;
                    sprite->durations[j] = *data++;
                    sprite->state = 2;
                    sprite->scaleY = 1.0f;
                    sprite->scaleX = 1.0f;
                    sprite->unk10 = 0.0f;
                    j++;
                    if (j >= total) {
                        break;
                    }
                    if (*(u32 *) at == 0x4332364C) {
                        at = at + ((s32 *) at)[1] + 8;
                        at = ALIGN4(at);
                    } else if (*(u32 *) at == 0x58494247) {
                        at = at + ((s32 *) at)[1] + 8;
                        at = at + ((s32 *) at)[1] + 8;
                    }
                }
                data += 4 - total;
                for (j = total; j < 4; j++) {
                    sprite->durations[j] = 0;
                }
            }
            break;
        }
    }
}

s32 FldBgReadFile(void) {
    switch (gFldBgReadStep) {
    case 0:
        gFldBgRead = FieldReadStart(0x81, 8, FieldHeapAlloc);
        gFldBgReadStep++;
        break;
    case 1:
        if (FieldReadState(gFldBgRead) == 2) {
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
    s32 temp_s1;
    s32 var_s0;
    s8 temp_v1_2;
    u8 temp_v1;
    S21FCD0_temp_v0 *temp_v0;
    temp_s1 = gFldBgList->count;
    if (gFldBgDrawOn != 0) {
        var_s0 = 0;
        if (temp_s1 > 0) {
            do {
                temp_v0 = FldBgGet(var_s0);
                temp_v1 = temp_v0->unk5;
                if ((temp_v1 & 1) && (temp_v1 & 2)) {
                    temp_v1_2 = temp_v0->unk4;
                    switch (temp_v1_2) {
                        case 0:
                            FldBgDraw640x512(temp_v0, temp_v0);
                            break;
                        case 1:
                            FldBgDraw1536x512(temp_v0, temp_v0);
                            break;
                        case 2:
                            FldBgDraw640x1536(temp_v0, temp_v0);
                            break;
                        case 3:
                            FldBgDraw1024x1024(temp_v0, temp_v0);
                            break;
                        case 4:
                            FldBgDraw1024x512(temp_v0, temp_v0);
                            break;
                        case 5:
                            FldBgDraw640x1024(temp_v0, temp_v0);
                            break;
                        case 6:
                            FldBgDraw1024x512Single(temp_v0, temp_v0);
                            break;
                        case 7:
                            FldBgDraw1024x1024Single(temp_v0, temp_v0);
                            break;
                    }
                }
                var_s0 += 1;
            }
            while (var_s0 < temp_s1);
        }
    }
}

void FldBgDraw640x512(BgPicture *bg, void *unused) {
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

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    wide = 512.0f;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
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
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw1536x512(BgPicture *bg, void *unused) {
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

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    wide = 1024.0f;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    x = left + 1024.0f;
    wide = 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw640x1536(BgPicture2 *bg, void *unused) {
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

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    wide = 512.0f;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 1024.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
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
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(third, 4, bg->texture2, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(fourth, 4, bg->texture3, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw1024x1024(BgPicture3 *bg, void *unused) {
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

    x = bg->x;
    x -= cx;
    py = bg->y;
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    wide = 1024.0f;
    left = x;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 1024.0f;
    x = left + 0.0f;
    y += 512.0f;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw1024x512(BgPicture *bg, void *unused) {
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

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
        x += 512.0f;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 512.0f;
    x = left + 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw640x1024(BgPicture2 *bg, void *unused) {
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

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    wide = 512.0f;
    q = 1.0f / bg->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    bottom = y + 512.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    third = (BgVertex *) p;
    x = left;
    y = top + 512.0f;
    wide = 512.0f;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    fourth = (BgVertex *) p;
    wide = 128.0f;
    y = top + 512.0f;
    x = left + 512.0f;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(third, 4, bg->texture2, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(fourth, 4, bg->texture3, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw1024x512Single(Wipe *wipe, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    WipeVertex *verts;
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

    px = wipe->x;
    x = px - cx;
    py = wipe->y;
    angle = (s32) (wipe->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = wipe->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    q = 1.0f / wipe->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = 1.0f;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(WipeVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, wipe->texture, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}

void FldBgDraw1024x1024Single(Wipe *wipe, void *unused) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    WipeVertex *verts;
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

    px = wipe->x;
    x = px - cx;
    y = wipe->y;
    y -= cy;
    angle = wipe->angle;
    scale = wipe->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    q = 1.0f / wipe->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 1024.0f;
        *p++ = q;
        *p++ = s;
        *p++ = 1.0f;
        *(s32 *) p = color;
        p++;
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
    (*(void (**)(WipeVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, wipe->texture, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
