/*
 * The field's sky: loads a map's sky file and draws it behind the scene.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_camera.h"

#pragma cc 991111-01
#define ANG_DEG(a) ((a) * 360.0 / 65536.0)

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} FileChunk;

typedef struct {
    s32 count;
    FileChunk chunks[1];
} FileChunks;

typedef struct {
    s32 flags;
    f32 unk4;
} MapSetting;

typedef struct {
    u8 pad0[0x44];
} TexEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    TexEntry *tex;
} S249790;

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} SkyVertex;

s32 FogIsOn(void);
extern s32 gFldSkyOn;
extern s32 gFldSkyTexId;
extern s32 gFldSkyParams;
extern void FieldReadFree(s32);
extern s32 FieldReadState(s32);
extern s32 FieldReadData(s32);
extern s32 FieldReadSectors(s32);
extern u8 FieldReadStart(s32, s32, s32 *);
extern void FieldHeapFree(s32);
extern s32 gFldSkyLoadPhase;
extern s32 FieldHeapAlloc;
extern u32 gFldSkyRead;
extern u8 *gSaveTimeOfDayPtr;
extern s32 gFieldTimeOfDayFileSize;
extern FileChunks *gFieldWorkBuffer;
extern f32 gFldSkyWidth;
extern f32 gFldSkyHeight;
extern f32 gFldSkyOffsetV;
extern s8 gFldSkyRepeat;
extern FileChunks *gFldSkyChunkList;
extern s32 gFldSkyTexNum;
extern S249790 gFldSkyTexName;
extern void FileChunkParse(void *, s32, FileChunks *);
extern s32 TexEntryLoad(void *);
extern void TexMapIdAdd(s32);
extern TexEntry *TexEntryFindOrFree(s32);
extern void MtxSinCos(s32, f32 *, f32 *);

void FldSkyFileLoad(void *file);

s32 WeatherTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirWeather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirWeather(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirWeather(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirWeather(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWWeather(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleWeather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulWeather(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Weather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyWeather(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterWeather(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeWeather(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossWeather(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotWeather(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisWeather(f32 *in, f32 *out) {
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

void FldSkyFree(void) {
    if (gFldSkyOn != 0) {
        (*(s32 (**)(s32))njReleaseTextureNumGSlot)(gFldSkyTexId);
        gFldSkyOn = 0;
    }
}

s32 *FldSkyParamsGet(void) {
    if (gFldSkyOn == 1) {
        return &gFldSkyParams;
    }
    return 0;
}

s32 FldSkyLoadStep(void) {
    s32 temp_v0;
    switch (gFldSkyLoadPhase) {
        case 0:
  do { gFldSkyRead = FieldReadStart(0x81, 7, &FieldHeapAlloc); gFldSkyLoadPhase += 1; } while (0); /* matching quirk */
            return 0;
        case 1:
            if (FieldReadState(gFldSkyRead) == 2) {
            if (FieldReadSectors(gFldSkyRead) != 0) {
                temp_v0 = FieldReadData(gFldSkyRead);
                FldSkyFileLoad(temp_v0);
                FieldHeapFree(temp_v0);
            }
            gFldSkyLoadPhase = 0;
            FieldReadFree(gFldSkyRead);
            return 1;
        }
            return 0;
        default:
            return 0;
    }
}

void FldSkyFileLoad(void *file) {
    FileChunk *chunk;
    FileChunk *end;
    s32 *data;
    s32 index;
    s32 found;
    s32 loaded;
    TexEntry *tex;
    s32 *bank;
    s32 unused[2];

    gFldSkyWidth = 712.0f;
    gFldSkyHeight = 512.0f;
    gFldSkyRepeat = 16;
    gFldSkyOffsetV = 0.25f;
    gFldSkyOn = 1;
    gFldSkyChunkList = gFieldWorkBuffer;
    FileChunkParse(file, gFieldTimeOfDayFileSize, gFieldWorkBuffer);
    chunk = gFldSkyChunkList->chunks;
    index = *gSaveTimeOfDayPtr;
    end = chunk + gFldSkyChunkList->count;
    found = 0;
    loaded = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48545344) {
            data = chunk->data;
            data = (s32 *) ((MapSetting *) data + index);
            if (((MapSetting *) data)->flags & 1) {
                gFldSkyRepeat = ((u8 *) data)[2];
                gFldSkyOffsetV = 0.5f - ((MapSetting *) data)->unk4;
            }
            chunk++;
        }
        if (chunk->tag == 0x594D4D44) {
            chunk++;
            found++;
        } else if (chunk->tag == 0x58494247) {
            if (found == index) {
                data = chunk->data;
                gFldSkyTexId = data[0];
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(data - 2);
                loaded = 1;
                break;
            }
            found++;
            chunk += 2;
        } else if (chunk->tag == 0x4332364C) {
            if (found == index) {
                data = chunk->data;
                bank = (*(s32 * (**) (s32)) memAllocSlot)(data[0]);
                (*(void (**)(s32 *, s32 *)) sysLzExpandSlot)(bank, data + 1);
                gFldSkyTexId = bank[2];
                TexMapIdAdd(gFldSkyTexId);
                TexEntryLoad(bank);
                (*(void (**)(s32 *)) memFreeSlot)(bank);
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
        gFldSkyTexNum = (u32) ((u8 *) tex - (u8 *) **(TexEntry ***) 0x1020BC) / 0x44;
    }
    gFldSkyTexName.unk0 = 0;
    gFldSkyTexName.unk4 = 0;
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
