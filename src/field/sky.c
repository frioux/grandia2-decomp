/*
 * The field's sky: loads a map's sky file and draws it behind the scene.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_camera.h"
#include "field_chunk.h"
#include "field_tex.h"
#include "field_read.h"
#include "field_heap.h"

#pragma cc 991111-01
#define ANG_DEG(a) ((a) * 360.0 / 65536.0)

/* a chunk of the sky's file: the settings of its tiles, one for each time of the day */
#define SKY_CHUNK_SETTINGS 0x48545344

typedef struct {
    u32 given : 1;    /* 0: the usual ones instead */
    u32 : 15;
    u32 repeat : 8;   /* how often the picture goes into a full turn */
    u32 : 8;
    f32 horizon;      /* where in the picture it is, 0.5 the middle */
} SkySetting;

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} SkyVertex;

extern s32 gFldSkyOn;
extern u32 gFldSkyTexId;
extern s32 D_0023B2A8;
extern s32 gFldSkyLoadPhase;
extern u32 gFldSkyRead;
extern u8 *gSaveTimeOfDayPtr;
extern s32 gFieldTimeOfDayFileSize;
extern void *gFieldWorkBuffer;
extern f32 gFldSkyWidth;
extern f32 gFldSkyHeight;
extern f32 gFldSkyOffsetV;
extern s8 gFldSkyRepeat;
extern FileChunkTable *gFldSkyChunkList;
extern s32 gFldSkyTexNum;
extern TexSlot gFldSkyTexName;

extern void TexMapIdAdd(u32 id);
extern void MtxSinCos(s32 angle, f32 *sine, f32 *cosine);
extern s32 FogIsOn(void);

void FldSkyFileLoad(void *file);

#define VEC_SUFFIX Weather
#include "field_vec_funcs.h"

void FldSkyFree(void) {
    if (gFldSkyOn != 0) {
        (*(s32 (**)(s32))njReleaseTextureNumGSlot)(gFldSkyTexId);
        gFldSkyOn = 0;
    }
}

s32 *FldSkyParamsGet(void) {
    if (gFldSkyOn == 1) {
        return &D_0023B2A8;
    }
    return NULL;
}

/* reads the map's sky file, a step a frame; 1 when done */
s32 FldSkyLoadStep(void) {
    void *file;

    switch (gFldSkyLoadPhase) {
    case 0:
        gFldSkyRead = FieldReadStart(0x81, 7, FieldHeapAlloc);
        gFldSkyLoadPhase++;
        break;
    case 1:
        if (FieldReadState(gFldSkyRead) == FIELD_READ_DONE) {
            if (FieldReadSectors(gFldSkyRead) != 0) {
                file = FieldReadData(gFldSkyRead);
                FldSkyFileLoad(file);
                FieldHeapFree(file);
            }
            gFldSkyLoadPhase = 0;
            FieldReadFree(gFldSkyRead);
            return 1;
        }
        return 0;
    default:
        break;
    }
    return 0;
}

/* takes the picture for this time of the day out of the file */
void FldSkyFileLoad(void *file) {
    FileChunkEntry *chunk;
    FileChunkEntry *end;
    s32 *data;
    s32 time;
    s32 found;
    s32 loaded;
    TexEntry *tex;
    TexChunk *unpacked;
    s32 unused[2];

    gFldSkyWidth = 712.0f;
    gFldSkyHeight = 512.0f;
    gFldSkyRepeat = 16;
    gFldSkyOffsetV = 0.25f;
    gFldSkyOn = 1;
    gFldSkyChunkList = gFieldWorkBuffer;
    FileChunkParse(file, gFieldTimeOfDayFileSize, gFieldWorkBuffer);
    chunk = gFldSkyChunkList->entries;
    time = *gSaveTimeOfDayPtr;
    end = chunk + gFldSkyChunkList->count;
    found = 0;
    loaded = 0;
    while (chunk < end) {
        if (chunk->id == SKY_CHUNK_SETTINGS) {
            data = chunk->data;
            data = (s32 *) ((SkySetting *) data + time);
            if (((SkySetting *) data)->given) {
                gFldSkyRepeat = ((SkySetting *) data)->repeat;
                gFldSkyOffsetV = 0.5f - ((SkySetting *) data)->horizon;
            }
            chunk++;
        }
        if (chunk->id == FILE_CHUNK_DMMY) {
            chunk++;
            found++;
        } else if (chunk->id == TEX_CHUNK_GBIX) {
            if (found == time) {
                data = chunk->data;
                gFldSkyTexId = data[0];
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(data - 2);
                loaded = 1;
                break;
            }
            found++;
            chunk += 2;
        } else if (chunk->id == TEX_CHUNK_PACKED) {
            if (found == time) {
                data = chunk->data;
                unpacked = memAlloc(data[0]);
                sysLzExpand(unpacked, data + 1);
                gFldSkyTexId = unpacked->id;
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(unpacked);
                memFree(unpacked);
                loaded = 1;
                break;
            }
            chunk++;
            found++;
        } else {
            chunk++;
        }
    }
    gFldSkyOn = 0;
    if (loaded) {
        gFldSkyOn = 1;
        tex = TexEntryFindOrFree(gFldSkyTexId);
        gFldSkyTexNum = (u32) ((u8 *) tex - (u8 *) gTexEntries) / sizeof(TexEntry);
    }
    gFldSkyTexName.name = NULL;
    gFldSkyTexName.attr = 0;
    gFldSkyTexName.tex = tex;
}

void FldSkyDraw(void) {
    SkyVertex *verts;
    SkyVertex *second;
    SkyVertex *third;
    f32 *p;
    f32 whole;
    f32 sine;
    f32 cosine;
    f32 wide, high, aspect;
    f32 cx, cy;
    f32 yaw, pitch, fov;
    f32 turn, scale;
    f32 tiles, step;
    f32 u, v, dt, half;
    f32 left, top, base;
    f32 x, y, s, t, q;
    f32 nx, ny;
    s32 color;
    s32 angle;
    s32 i;

    if (gFldSkyOn == 0) {
        return;
    }
    color = -1;
    wide = gFldSkyWidth;
    high = gFldSkyHeight;
    aspect = wide / high;
    cx = wide * 0.5f;
    cy = high * 0.5f;
    turn = -camField.roll;
    yaw = -ANG_DEG(camField.yaw);
    v = ANG_DEG(camField.pitch);
    fov = ANG_DEG(camField.fov);
    scale = camField.zoom;
    tiles = gFldSkyRepeat;
    step = 360.0f / tiles;
    dt = fov / step;
    base = gFldSkyOffsetV;
    u = (*(f32(**)(f32, f32 *)) modff_2Slot)(yaw / step, &whole) + 0.5f;
    v = v / (360.0f / (tiles * aspect));
    v += base + 0.5f;
    half = dt * 0.5f;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    q = 1.0f / 65535.0f;
    p = (f32 *) verts;
    x = -cx * 3.0f;
    y = -cy * 3.0f;
    s = u - half * 3.0f;
    t = v - half * 3.0f;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    second = (SkyVertex *) p;
    x = -cx * 3.0f;
    y = -cy;
    s = u - half * 3.0f;
    t = v - half;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    third = (SkyVertex *) p;
    x = -cx * 3.0f;
    y = cy;
    s = u - half * 3.0f;
    t = v + half;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    angle = turn;
    p = (f32 *) verts;
    for (i = 0; i < 24; i++) {
        x = *p++;
        y = *p--;
        x *= scale;
        y *= scale;
        MtxSinCos(angle, &sine, &cosine);
        nx = x * cosine + y * -sine + cx;
        ny = x * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(verts, 8, gFldSkyTexNum, 0);
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(second, 8, gFldSkyTexNum, 0);
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(third, 8, gFldSkyTexNum, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
