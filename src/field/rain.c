/*
 * Rain (drops, splashes and the ground triangles they land on) and the lens
 * flare.
 */

#include "common.h"
#include "ninja.h"
#include "slots.h"
#include "field_camera.h"
#include "field_heap.h"
#include "field_model.h"
#include "field_rain.h"

#define DrawLines(lines, count, mode)                                                                        \
    (*(void (**)(RainLines *, s32, s32)) njDrawLine3DSlot)(lines, count, mode)
#define DrawSplash(vertices) (*(void (**)(SplashVertex *, s32)) njDrawTexture3DExSetDataSlot)(vertices, 4)
#pragma cc 991111-01

typedef struct {
    NJS_VECTOR head;
    NJS_VECTOR tail;
} RainDrop;

typedef struct {
    s8 active;
    f32 alpha;
} RainDropState;

typedef struct {
    s8 active;
    s8 frame;
    s8 tick;
    s8 period;
    NJS_VECTOR pos;
} RainSplash;

typedef struct {
    s32 head;
    s32 tail;
} RainColor;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} SplashVertex;

typedef struct {
    void *points;
    s32 *colors;
    void *uv;
    s32 count;
} RainLines;

/* a triangle of a model part that rain falls on */
typedef struct {
    s16 v[3];     /* its corners, in gFldRainVerts */
    s16 pad6;
    f32 cx;       /* its middle, from above */
    f32 cz;
    f32 radius;
} RoofTriangle;

#define RAIN_VERTS_MAX 0x400
#define RAIN_TRIS_MAX  0x400

/* a chunk of vertices, as the Ninja library has them */
typedef struct {
    s16 type;     /* VERTEX_* */
    s16 size;
    s16 offset;
    s16 count;
    f32 data[1];
} VertexChunk;

#define VERTEX_NORMAL       0x29 /* 6 words a vertex */
#define VERTEX_NORMAL_COLOR 0x2A /* 7 */

/* a point seen from above */
typedef struct {
    f32 x;
    f32 z;
} RoofPoint;

extern f32 gFldRainCameraYaw;
extern NJS_VECTOR gFldRainPrevLookAt;
extern RainDrop *gFldRainDrops;
extern RainDropState *gFldRainDropFlags;
extern RainSplash *gFldRainSplashes;
extern s32 gFldRainDropCount;
extern f32 gFldRainSpawnHeight;
extern f32 gFldRainFloorHeight;
extern f32 gFldRainSpread;
extern f32 gFldRainDropRate;
extern NJS_VECTOR gFldRainVelocity;
extern f32 gFldRainStreakLength;
extern s32 gFldRainSplashCount;
extern f32 gFldRainSplashRate;
extern s32 gFldRainSplashMode;
extern f32 gFldRainDropAccum;
extern f32 gFldRainSplashAccum;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainCameraMode;
extern NJS_VECTOR *gFldRainVerts;
extern RoofTriangle *gFldRainTris;
extern s32 gFldRainAdditive;
extern s32 gFldRainHeadAlpha;
extern s32 gFldRainTailAlpha;
extern s32 gFldRainHeadShade;
extern s32 gFldRainTailShade;
extern s32 gFldRainShowRoofs;
extern s32 gFldRainQuadsOn;
extern NJS_VECTOR gFldRainSplashCorners[4];
extern f32 OccRandSpread(f32);
extern s32 gFldRainTriCull;
extern s16 gFldLensFlareMask;
extern u16 gFldLensFlareOn;
extern f32 gFldLensFlareScale;
extern f32 gFldLensFlareDefaultDistance;
extern f32 gFldLensFlareDistance;
extern f32 gFldLensFlareAngle;
extern LensFlareOffset gFldLensFlareOffset;
extern s16 gFldLensFlareLevel;
extern LensFlarePart gFldLensFlareColors[8];

void FldRainDropSpawn(s32 i);
void FldRainDropKill(s32 i);
void FldRainSplashSpawn(s32 i);
void FldRainSplashKill(s32 i);
void FldRainTrisGather(FieldNode *node);
void FldRainTrisInit(void);
s32 FldRainGroundHeight(NJS_VECTOR *at, f32 *height);
s32 FldRainTriContains(NJS_VECTOR *v, NJS_VECTOR *at);
s32 FldRainTriSideTest(RoofPoint *line, RoofPoint *p, RoofPoint *q);
s32 FldRainTriHeight(NJS_VECTOR *tri, NJS_VECTOR *at, f32 *height);
void FldRainDropQuadBuild(void);
void FldRainDraw(void);

/* the drops there can be at once follow from the rate and how long one falls */
void FldRainStart(RainStart *start) {
    s32 count;
    s32 drops;
    s32 i;
    void *splashes;
    FieldCamera *camera;

    if (gFldRainDropCount > 0) {
        return;
    }
    count = ceilf_3(ceilf_3(__builtin_fabsf((start->bottom - start->top) / start->velocity[1])) * start->dropRate);
    gFldRainSplashRate = start->dropRate * 0.2f + 0.1f;
    drops = gFldRainSplashRate * 32.0f;
    gFldRainDrops = FieldHeapAlloc(count * sizeof(RainDrop));
    gFldRainDropFlags = FieldHeapAlloc(count * sizeof(RainDropState));
    gFldRainSplashes = splashes = FieldHeapAlloc(drops * sizeof(RainSplash));
    if (gFldRainDrops == NULL || gFldRainDropFlags == NULL || splashes == NULL) {
        if (gFldRainSplashes != NULL) {
            FieldHeapFree(gFldRainSplashes);
            gFldRainSplashes = NULL;
        }
        if (gFldRainDropFlags != NULL) {
            FieldHeapFree(gFldRainDropFlags);
            gFldRainDropFlags = NULL;
        }
        if (gFldRainDrops != NULL) {
            FieldHeapFree(gFldRainDrops);
            gFldRainDrops = NULL;
        }
        return;
    }
    for (i = 0; i < count; i++) {
        FldRainDropKill(i);
    }
    for (i = 0; i < drops; i++) {
        FldRainSplashKill(i);
    }
    gFldRainDropCount = count;
    gFldRainSpawnHeight = start->top;
    gFldRainFloorHeight = start->bottom;
    gFldRainSpread = start->spread;
    gFldRainDropRate = start->dropRate;
    gFldRainVelocity.x = start->velocity[0];
    gFldRainVelocity.y = start->velocity[1];
    gFldRainVelocity.z = start->velocity[2];
    gFldRainStreakLength = start->streak;
    gFldRainSplashMode = start->splashMode;
    gFldRainSplashCount = drops;
    camera = CamGet();
    gFldRainPrevLookAt.x = camera->lookAt[0];
    gFldRainPrevLookAt.y = camera->lookAt[1];
    gFldRainPrevLookAt.z = camera->lookAt[2];
    gFldRainCameraYaw = camField.yaw * 360.0 / 65536.0;
}

static inline f32 VectorLength(NJS_VECTOR *v) {
    return njSqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* moves the rain and its splashes on by a frame */
void FldRainUpdate(void) {
    FieldCamera *camera;
    RainDrop *drop;
    NJS_VECTOR *tail;
    RainSplash *splash;
    NJS_VECTOR v;
    f32 ground;
    f32 moveX, moveY, moveZ;
    f32 windX, windY, windZ;
    f32 length, scale, whole;
    s32 i, j, count;

    if (gFldRainDropCount <= 0) {
        return;
    }
    camera = CamGet();
    ground = camField.lookAt[1] + gFldRainFloorHeight;
    moveX = gFldRainPrevLookAt.x - camera->lookAt[0];
    moveY = gFldRainPrevLookAt.y - camera->lookAt[1];
    moveZ = gFldRainPrevLookAt.z - camera->lookAt[2];
    if (gFldRainCameraMode == 0) {
        windX = moveX * 0.2f;
        windY = moveY * 0.2f;
        windZ = moveZ * 0.2f;
    } else {
        windZ = windX = windY = 0.0f;
    }
    if (njSqrt(windX * windX + windY * windY + windZ * windZ) > 300.0f) {
        windZ = windX = windY = 0.0f;
    }
    for (i = 0; i < gFldRainDropCount; i++) {
        if (gFldRainDropFlags[i].active) {
            drop = &gFldRainDrops[i];
            tail = &drop->tail;
            tail->x += gFldRainVelocity.x;
            tail->y += gFldRainVelocity.y;
            tail->z += gFldRainVelocity.z;
            if (gFldRainCameraMode == 1) {
                tail->x -= moveX;
                tail->y -= moveY;
                tail->z -= moveZ;
            }
            v.x = tail->x - camField.eye[0] * 0.4f;
            v.y = tail->y - camField.eye[1] * 0.8f;
            v.z = tail->z - camField.eye[2] * 0.4f;
            length = VectorLength(&v);
            if (length <= camField.dist) {
                length = length / camField.dist;
                length = 1.0f - length;
                scale = length * 4.0f + 1.0f;
                length += 1.0f;
                gFldRainDropFlags[i].alpha = length;
                length = scale;
            } else {
                length = camField.dist / length;
                gFldRainDropFlags[i].alpha = length;
            }
            v.x = gFldRainVelocity.x;
            v.y = gFldRainVelocity.y;
            v.z = gFldRainVelocity.z;
            scale = gFldRainStreakLength;
            scale /= VectorLength(&v);
            drop->head.x = tail->x - gFldRainVelocity.x * scale * length - windX * scale * length;
            drop->head.y = tail->y - gFldRainVelocity.y * scale * length - windY * scale * length;
            drop->head.z = tail->z - gFldRainVelocity.z * scale * length - windZ * scale * length;
            if (drop->head.y < ground) {
                FldRainDropKill(i);
            }
        }
    }
    gFldRainDropAccum += gFldRainDropRate;
    if (gFldRainDropAccum >= 1.0f) {
        whole = floorf(gFldRainDropAccum);
        count = whole;
        gFldRainDropAccum -= whole;
    } else {
        count = 0;
    }
    for (i = 0; i < gFldRainDropCount && count > 0; i++) {
        if (!gFldRainDropFlags[i].active) {
            FldRainDropSpawn(i);
            count--;
        }
    }
    gFldRainPrevLookAt.x = camera->lookAt[0];
    gFldRainPrevLookAt.y = camera->lookAt[1];
    gFldRainPrevLookAt.z = camera->lookAt[2];
    gFldRainCameraYaw = camera->yaw * 360.0 / 65536.0;
    if (gFldRainSplashMode == 0) {
        return;
    }
    for (i = 0; i < gFldRainSplashCount; i++) {
        splash = &gFldRainSplashes[i];
        if (splash->active) {
            if (++splash->tick >= splash->period) {
                splash->tick = 0;
                if (++splash->frame >= 8) {
                    FldRainSplashKill(i);
                }
            }
        }
    }
    gFldRainSplashAccum += gFldRainSplashRate;
    if (gFldRainSplashAccum >= 1.0f) {
        whole = floorf(gFldRainSplashAccum);
        count = whole;
        gFldRainSplashAccum -= whole;
    } else {
        count = 0;
    }
    gFldRainVerts = FieldHeapAlloc(RAIN_VERTS_MAX * sizeof(NJS_VECTOR));
    gFldRainTris = FieldHeapAlloc(RAIN_TRIS_MAX * sizeof(RoofTriangle));
    if (gFldRainVerts != NULL && gFldRainTris != NULL) {
        gFldRainVertexCount = 0;
        gFldRainTriCount = 0;
        for (j = 0; j < fldModelTable->count; j++) {
            if (fldModelTable->items[j]->attr & 1) {
                FldRainTrisGather(fldModelTable->items[j]->root);
            }
        }
        FldRainTrisInit();
        for (i = 0; i < gFldRainSplashCount && count > 0; i++) {
            if (!gFldRainSplashes[i].active) {
                FldRainSplashSpawn(i);
                count--;
            }
        }
    }
    if (gFldRainTris != NULL) {
        FieldHeapFree(gFldRainTris);
    }
    if (gFldRainVerts != NULL) {
        FieldHeapFree(gFldRainVerts);
    }
}

/* draws the rain, its splashes and, to test, the roofs it falls on */
void FldRainDrawAll(void) {
    RainLines lines;
    SplashVertex q[4];
    RainLines edges;
    RainColor *colors;
    RainSplash *splash;
    RoofTriangle *tri;
    NJS_VECTOR *points;
    s32 *edgeColors;
    s32 head, tail, color;
    f32 u, v;
    s32 i;
    s32 headColor, tailColor;
    f32 alpha;
    RainColor *pair;
    s32 a, b, c;

    if (gFldRainDropCount <= 0) {
        return;
    }
    head = (gFldRainHeadShade << 16) + (gFldRainHeadShade << 8) + gFldRainHeadShade;
    tail = (gFldRainTailShade << 16) + (gFldRainTailShade << 8) + gFldRainTailShade;
    colors = FieldHeapAlloc(gFldRainDropCount * sizeof(RainColor));
    if (colors == NULL) {
        return;
    }
    for (i = 0; i < gFldRainDropCount; i++) {
        pair = &colors[i];
        headColor = head + ((s32) (gFldRainHeadAlpha * gFldRainDropFlags[i].alpha) << 24);
        tailColor = tail + ((s32) (gFldRainTailAlpha * gFldRainDropFlags[i].alpha) << 24);
        pair->head = headColor;
        pair->tail = tailColor;
    }
    lines.points = gFldRainDrops;
    lines.colors = (s32 *) colors;
    lines.uv = NULL;
    lines.count = gFldRainDropCount * 2;
    if (gFldRainAdditive == 0) {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        DrawLines(&lines, gFldRainDropCount, 0x40);
        if (gFldRainQuadsOn == 1) {
            FldRainDraw();
        }
    } else {
        njColorBlendingMode(1, 10);
        DrawLines(&lines, gFldRainDropCount, 0x40);
        if (gFldRainQuadsOn == 1) {
            FldRainDraw();
        }
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
    FieldHeapFree(colors);
    if (gFldRainSplashMode == 0) {
        return;
    }
    if ((*(s32(**)(s32)) njSetTextureNumGSlot)(0x2001) != 1) {
        (*(s32(**)(s32)) njSetTextureNumGSlot)(0x1000);
    }
    if (gFldRainSplashMode & RAIN_SPLASH_UP) {
        FldRainDropQuadBuild();
    }
    (*(void (**)(s32)) njDrawTexture3DExStartSlot)(1);
    for (i = 0; i < gFldRainSplashCount; i++) {
        splash = &gFldRainSplashes[i];
        if (splash->active) {
            u = (splash->frame & 3) * 0.25f;
            q[0].u = u;
            q[1].u = u;
            q[2].u = u + 0.25f;
            q[3].u = u + 0.25f;
            v = 0.25f;
            if (splash->frame < 4) {
                v = 0.0f;
            }
            color = 0x90FFFFFF - (splash->frame << 28);
            q[0].color = color;
            q[1].color = color;
            q[2].color = color;
            q[3].color = color;
            if (gFldRainSplashMode & RAIN_SPLASH_FLAT) {
                q[0].x = splash->pos.x - 32.0f;
                q[0].y = splash->pos.y;
                q[0].z = splash->pos.z - 32.0f;
                q[0].v = v + 0.5f;
                q[1].x = splash->pos.x - 32.0f;
                q[1].y = splash->pos.y;
                q[1].z = splash->pos.z + 32.0f;
                q[1].v = v + 0.75f;
                q[2].x = splash->pos.x + 32.0f;
                q[2].y = splash->pos.y;
                q[2].z = splash->pos.z - 32.0f;
                q[2].v = v + 0.5f;
                q[3].x = splash->pos.x + 32.0f;
                q[3].y = splash->pos.y;
                q[3].z = splash->pos.z + 32.0f;
                q[3].v = v + 0.75f;
                DrawSplash(q);
            }
            if (gFldRainSplashMode & RAIN_SPLASH_UP) {
                q[0].x = splash->pos.x + gFldRainSplashCorners[0].x;
                q[0].y = splash->pos.y + gFldRainSplashCorners[0].y;
                q[0].z = splash->pos.z + gFldRainSplashCorners[0].z;
                q[0].v = v;
                q[1].x = splash->pos.x + gFldRainSplashCorners[1].x;
                q[1].y = splash->pos.y + gFldRainSplashCorners[1].y;
                q[1].z = splash->pos.z + gFldRainSplashCorners[1].z;
                q[1].v = v + 0.25f;
                q[2].x = splash->pos.x + gFldRainSplashCorners[2].x;
                q[2].y = splash->pos.y + gFldRainSplashCorners[2].y;
                q[2].z = splash->pos.z + gFldRainSplashCorners[2].z;
                q[2].v = v;
                q[3].x = splash->pos.x + gFldRainSplashCorners[3].x;
                q[3].y = splash->pos.y + gFldRainSplashCorners[3].y;
                q[3].z = splash->pos.z + gFldRainSplashCorners[3].z;
                q[3].v = v + 0.25f;
                DrawSplash(q);
            }
        }
    }
    (*(void (**)(void)) njDrawTexture3DExEndSlot)();
    if (gFldRainShowRoofs == 0) {
        return;
    }
    points = FieldHeapAlloc(4 * sizeof(NJS_VECTOR));
    edgeColors = FieldHeapAlloc(4 * sizeof(s32));
    if (points == NULL || edgeColors == NULL) {
        if (points != NULL) {
            FieldHeapFree(points);
        }
        if (edgeColors != NULL) {
            FieldHeapFree(edgeColors);
        }
        return;
    }
    edges.points = points;
    edges.colors = edgeColors;
    edges.uv = NULL;
    edges.count = 4;
    for (i = 0; i < 4; i++) {
        edgeColors[i] = 0xFF808080;
    }
    for (i = 0; i < gFldRainTriCount; i++) {
        a = gFldRainTris[i].v[0];
        b = gFldRainTris[i].v[1];
        c = gFldRainTris[i].v[2];
        if (a >= gFldRainVertexCount || b >= gFldRainVertexCount || c >= gFldRainVertexCount) {
            break;
        }
        points[0].x = gFldRainVerts[a].x;
        points[0].y = gFldRainVerts[a].y + 1.0f;
        points[0].z = gFldRainVerts[a].z;
        points[1].x = gFldRainVerts[b].x;
        points[1].y = gFldRainVerts[b].y + 1.0f;
        points[1].z = gFldRainVerts[b].z;
        points[2].x = gFldRainVerts[c].x;
        points[2].y = gFldRainVerts[c].y + 1.0f;
        points[2].z = gFldRainVerts[c].z;
        points[3].x = points[0].x;
        points[3].y = points[0].y;
        points[3].z = points[0].z;
        DrawLines(&edges, 3, 2);
    }
    FieldHeapFree(edgeColors);
    FieldHeapFree(points);
}

void FldRainFree(void) {
    if (gFldRainDropCount > 0) {
        FieldHeapFree(gFldRainSplashes);
        FieldHeapFree(gFldRainDropFlags);
        FieldHeapFree(gFldRainDrops);
        gFldRainSplashes = NULL;
        gFldRainDropFlags = NULL;
        gFldRainDrops = NULL;
        gFldRainDropAccum = 0;
        gFldRainDropCount = 0;
        gFldRainSplashCount = 0;
        gFldRainVertexCount = 0;
        gFldRainTriCount = 0;
    }
}

void FldRainDropSpawn(s32 i) {
    FieldCamera *camera = CamGet();
    RainDrop *drop;
    NJS_VECTOR *tail;

    gFldRainDropFlags[i].active = 1;
    drop = &gFldRainDrops[i];
    tail = &drop->tail;
    drop->tail.x = camera->lookAt[0] + OccRandSpread(gFldRainSpread);
    tail->y = camera->lookAt[1] + gFldRainSpawnHeight;
    tail->z = camera->lookAt[2] + OccRandSpread(gFldRainSpread);
    drop->head.x = drop->tail.x;
    drop->head.y = tail->y;
    drop->head.z = tail->z;
}

/* frees a drop and puts it far out of sight */
void FldRainDropKill(s32 i) {
    RainDrop *drop;
    NJS_VECTOR *tail;

    gFldRainDropFlags[i].active = 0;
    drop = &gFldRainDrops[i];
    tail = &drop->tail;
    drop->tail.x = -8000.0f;
    tail->z = -8000.0f;
    tail->y = -8000.0f;
    drop->head.x = drop->tail.x;
    drop->head.y = tail->y;
    drop->head.z = tail->z;
}

/* a splash somewhere near the point the camera looks at, if there is ground */
void FldRainSplashSpawn(s32 i) {
    RainSplash *splash = &gFldRainSplashes[i];
    FieldCamera *camera;
    NJS_VECTOR pos;
    f32 ground;

    splash->frame = 0;
    splash->tick = 0;
    splash->active = 1;
    splash->period = 4;
    camera = CamGet();
    pos.x = camera->lookAt[0] + OccRandSpread(gFldRainSpread);
    pos.y = camera->lookAt[1];
    pos.z = camera->lookAt[2] + OccRandSpread(gFldRainSpread);
    if (FldRainGroundHeight(&pos, &ground) == 1) {
        splash->pos.x = pos.x;
        splash->pos.y = ground + 1.0f;
        splash->pos.z = pos.z;
    } else {
        splash->active = 0;
    }
}

void FldRainSplashKill(s32 i) {
    RainSplash *splash = gFldRainSplashes;

    splash += i;
    splash->active = 0;
}

/* counts gets the vertices and triangles gathered */
void FldRainGetSetup(f32 *setup, f32 *counts) {
    setup[RAIN_DROP_COUNT] = gFldRainDropCount;
    setup[RAIN_TOP] = gFldRainSpawnHeight;
    setup[RAIN_BOTTOM] = gFldRainFloorHeight;
    setup[RAIN_SPREAD] = gFldRainSpread;
    setup[RAIN_DROP_RATE] = gFldRainDropRate;
    setup[RAIN_VELOCITY_X] = gFldRainVelocity.x;
    setup[RAIN_VELOCITY_Y] = gFldRainVelocity.y;
    setup[RAIN_VELOCITY_Z] = gFldRainVelocity.z;
    setup[RAIN_STREAK] = gFldRainStreakLength;
    setup[RAIN_SPLASH_COUNT] = gFldRainSplashCount;
    setup[RAIN_SPLASH_RATE] = gFldRainSplashRate;
    setup[RAIN_TRI_CULL] = gFldRainTriCull;
    setup[RAIN_SHOW_ROOFS] = gFldRainShowRoofs;
    setup[RAIN_SPLASH_MODE] = gFldRainSplashMode;
    setup[RAIN_QUADS] = gFldRainQuadsOn;
    counts[0] = gFldRainVertexCount;
    counts[1] = gFldRainTriCount;
}

/* changes the values whose bits are set, in the order of RainSetup */
void FldRainSetSetup(f32 *setup, s32 which) {
    if (which & (1 << RAIN_TOP)) {
        gFldRainSpawnHeight = setup[RAIN_TOP];
    }
    if (which & (1 << RAIN_BOTTOM)) {
        gFldRainFloorHeight = setup[RAIN_BOTTOM];
    }
    if (which & (1 << RAIN_SPREAD)) {
        gFldRainSpread = setup[RAIN_SPREAD];
    }
    if (which & (1 << RAIN_DROP_RATE)) {
        gFldRainDropRate = setup[RAIN_DROP_RATE];
    }
    if (which & (1 << RAIN_VELOCITY_X)) {
        gFldRainVelocity.x = setup[RAIN_VELOCITY_X];
    }
    if (which & (1 << RAIN_VELOCITY_Y)) {
        gFldRainVelocity.y = setup[RAIN_VELOCITY_Y];
    }
    if (which & (1 << RAIN_VELOCITY_Z)) {
        gFldRainVelocity.z = setup[RAIN_VELOCITY_Z];
    }
    if (which & (1 << RAIN_STREAK)) {
        gFldRainStreakLength = setup[RAIN_STREAK];
    }
    if (which & (1 << RAIN_SPLASH_RATE)) {
        gFldRainSplashRate = setup[RAIN_SPLASH_RATE];
    }
    if (which & (1 << RAIN_TRI_CULL)) {
        gFldRainTriCull = (s32) setup[RAIN_TRI_CULL] & 1;
    }
    if (which & (1 << RAIN_SHOW_ROOFS)) {
        gFldRainShowRoofs = (s32) setup[RAIN_SHOW_ROOFS] & 1;
    }
    if (which & (1 << RAIN_SPLASH_MODE)) {
        gFldRainSplashMode = (s32) setup[RAIN_SPLASH_MODE] & 3;
    }
    if (which & (1 << RAIN_QUADS)) {
        gFldRainQuadsOn = (s32) setup[RAIN_QUADS] & 1;
    }
}

void FldRainGetFlags(s32 *look) {
    look[RAIN_CAMERA_MODE] = gFldRainCameraMode;
    look[RAIN_ADDITIVE] = gFldRainAdditive;
    look[RAIN_HEAD_ALPHA] = gFldRainHeadAlpha;
    look[RAIN_TAIL_ALPHA] = gFldRainTailAlpha;
    look[RAIN_HEAD_SHADE] = gFldRainHeadShade;
    look[RAIN_TAIL_SHADE] = gFldRainTailShade;
}

void FldRainSetFlags(s32 *look, s32 which) {
    if (which & (1 << RAIN_CAMERA_MODE)) {
        gFldRainCameraMode = look[RAIN_CAMERA_MODE] & 1;
    }
    if (which & (1 << RAIN_ADDITIVE)) {
        gFldRainAdditive = look[RAIN_ADDITIVE] & 1;
    }
    if (which & (1 << RAIN_HEAD_ALPHA)) {
        gFldRainHeadAlpha = look[RAIN_HEAD_ALPHA] & 0xFF;
    }
    if (which & (1 << RAIN_TAIL_ALPHA)) {
        gFldRainTailAlpha = look[RAIN_TAIL_ALPHA] & 0xFF;
    }
    if (which & (1 << RAIN_HEAD_SHADE)) {
        gFldRainHeadShade = look[RAIN_HEAD_SHADE] & 0xFF;
    }
    if (which & (1 << RAIN_TAIL_SHADE)) {
        gFldRainTailShade = look[RAIN_TAIL_SHADE] & 0xFF;
    }
}

/* gathers the vertices and triangles of the model parts that rain falls on, near the camera */
void FldRainTrisGather(FieldNode *node) {
    FieldCamera *camera;
    FieldNodeModel *model;
    RoofTriangle *tri;
    RoofTriangle *last;
    f32 *data;
    s16 *p;
    f32 dx, dz, distance;
    s32 first;
    s32 type, count, code, strips, len;
    u32 word;
    s32 texture, extra;
    s32 done;
    s32 i, j, k;
    u32 mode;
    s16 size;
    camera = CamGet();
    if ((s16) node->flags == (FIELD_NODE_BOUNDS | 1)) {
        if (node->model != NULL) {
            FldRainTrisGather((FieldNode *) node->model);
        }
        return;
    }
    if (node->child != NULL) {
        FldRainTrisGather(node->child);
    }
    if (node->next != NULL) {
        FldRainTrisGather(node->next);
    }
    if (!(node->hidden & 1)) {
        return;
    }
    model = node->model;
    first = gFldRainVertexCount;
    if (model == NULL) {
        return;
    }
    data = (f32 *) model->vlist;
    p = model->plist;
    if (data == NULL || p == NULL) {
        return;
    }
    type = ((VertexChunk *) data)->type;
    count = ((VertexChunk *) data)->count;
    if (type != VERTEX_NORMAL && type != VERTEX_NORMAL_COLOR) {
        return;
    }
    dx = fabsf(model->centre[0] - camera->lookAt[0]);
    dz = fabsf(model->centre[2] - camera->lookAt[2]);
    if (dx > dz) {
        distance = dx + dz * 0.5f;
    } else {
        distance = dz + dx * 0.5f;
    }
    if (distance > gFldRainSpread * 0.5f + model->radius) {
        return;
    }
    data += 2;
    for (i = 0; i < count; i++) {
        gFldRainVerts[gFldRainVertexCount].x = *data++;
        gFldRainVerts[gFldRainVertexCount].y = *data++;
        gFldRainVerts[gFldRainVertexCount].z = *data;
        gFldRainVertexCount++;
        if (gFldRainVertexCount >= RAIN_VERTS_MAX) {
            break;
        }
        if (type == VERTEX_NORMAL) {
            data += 4;
        } else {
            data += 5;
        }
    }
    done = 0;
    do {
        code = *(u16 *) p;
        size = ((u16 *) p)[1];
        word = ((u16 *) p)[2];
        mode = word >> 14;
        strips = word & 0x3FFF;
        code &= 0xFF;
        switch (code) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            p++;
            break;
        case 8:
            p += 2;
            break;
        case 0x40:
        case 0x41:
        case 0x42:
            tri = &gFldRainTris[gFldRainTriCount];
            texture = code == 0x40 ? 0 : 2;
            p += 3;
            switch (mode) {
            case 0:
                extra = 0;
                break;
            case 0x4000: /* never: the shift has left 0 to 3 (looks unintended) */
                extra = 1;
                break;
            }
            for (j = 0; j < strips; j++) {
                len = *p++;
                len = len > -1 ? len : -len;
                if (gFldRainTriCount + len - 2 >= RAIN_TRIS_MAX) {
                    done = 1;
                    break;
                }
                last = tri;
                tri->v[0] = *p++ + first;
                p += texture;
                tri->v[1] = *p++ + first;
                p += texture;
                tri->v[2] = *p++ + first;
                p += texture;
                p += extra;
                tri++;
                gFldRainTriCount++;
                for (k = 3; k < len; k++) {
                    tri->v[0] = last->v[1];
                    tri->v[1] = last->v[2];
                    tri->v[2] = *p++ + first;
                    p += texture;
                    p += extra;
                    gFldRainTriCount++;
                    last = tri++;
                }
            }
            break;
        case 0xFF:
            done = 1;
            break;
        default:
            p += size + 2;
            break;
        }
    } while (!done);
}

/* works out each triangle's middle and reach, seen from above */
void FldRainTrisInit(void) {
    NJS_VECTOR p[3];
    RoofTriangle *tri;
    f32 cx;
    f32 cz;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    for (i = 0; i < gFldRainTriCount; i++) {
        tri = &gFldRainTris[i];
        for (j = 0; j < 3; j++) {
            NJS_VECTOR *v = &gFldRainVerts[tri->v[j]];

            p[j].x = v->x;
            p[j].y = v->y;
            p[j].z = v->z;
        }
        cx = (p[0].x + p[1].x + p[2].x) * 0.333333f;
        cz = (p[0].z + p[1].z + p[2].z) * 0.333333f;
        dx = __builtin_fabsf(cx - p[0].x);
        dz = __builtin_fabsf(cz - p[0].z);
        if (dz < dx) {
            tri->radius = dx + dz * 0.5f;
        } else {
            tri->radius = dz + dx * 0.5f;
        }
        tri->cx = cx;
        tri->cz = cz;
    }
}

/* the highest triangle above or below a point; 0 if there is none */
s32 FldRainGroundHeight(NJS_VECTOR *at, f32 *height) {
    NJS_VECTOR p[3];
    f32 y;
    RoofTriangle *tri;
    f32 dx;
    f32 dz;
    f32 reach;
    s32 found = 0;
    s32 i;
    s32 j;

    for (i = 0; i < gFldRainTriCount; i++) {
        tri = &gFldRainTris[i];
        for (j = 0; j < 3; j++) {
            NJS_VECTOR *v = &gFldRainVerts[tri->v[j]];

            p[j].x = v->x;
            p[j].y = v->y;
            p[j].z = v->z;
        }
        if (gFldRainTriCull == 1) {
            dx = __builtin_fabsf(tri->cx - at->x);
            dz = __builtin_fabsf(tri->cz - at->z);
            if (dz < dx) {
                reach = dx + dz * 0.5f;
            } else {
                reach = dz + dx * 0.5f;
            }
            if (tri->radius < reach) {
                continue;
            }
        }
        if (FldRainTriContains(p, at) != 0 && FldRainTriHeight(p, at, &y) != 0) {
            if (found != 0) {
                if (*height < y) {
                    *height = y;
                }
            } else {
                found = 1;
                *height = y;
            }
        }
    }
    return found;
}

/* whether a triangle holds a point, seen from above */
s32 FldRainTriContains(NJS_VECTOR *v, NJS_VECTOR *at) {
    RoofPoint tri[3];
    RoofPoint p;
    s32 i;

    for (i = 0; i < 3; i++) {
        p.x = at->x;
        p.z = at->z;
        switch (i) {
        case 0:
            tri[0].x = v[0].x;
            tri[0].z = v[0].z;
            tri[1].x = v[1].x;
            tri[1].z = v[1].z;
            tri[2].x = v[2].x;
            tri[2].z = v[2].z;
            break;
        case 1:
            tri[0].x = v[1].x;
            tri[0].z = v[1].z;
            tri[1].x = v[2].x;
            tri[1].z = v[2].z;
            tri[2].x = v[0].x;
            tri[2].z = v[0].z;
            break;
        case 2:
            tri[0].x = v[0].x;
            tri[0].z = v[0].z;
            tri[1].x = v[2].x;
            tri[1].z = v[2].z;
            tri[2].x = v[1].x;
            tri[2].z = v[1].z;
            break;
        default:
            return 0;
        }
        if (FldRainTriSideTest(&tri[0], &tri[2], &p) == 0) {
            return 0;
        }
    }
    return 1;
}

/* whether two points lie on the same side of a line */
s32 FldRainTriSideTest(RoofPoint *line, RoofPoint *p, RoofPoint *q) {
    f32 dx, dz;
    double a;
    f32 slope, base;
    f32 atQ;

    a = line[1].x - line[0].x;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dx = a;
    a = line[1].z - line[0].z;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dz = a;
    if (dx == 0.0f && dz == 0.0f) {
        return 0;
    }
    if (dx == 0.0f) {
        if ((line[0].x <= p->x && line[0].x <= q->x) || (p->x < line[0].x && q->x < line[0].x))
            return 1;
        return 0;
    }
    if (dz == 0.0f) {
        if ((line[0].z <= p->z && line[0].z <= q->z) || (p->z < line[0].z && q->z < line[0].z))
            return 1;
        return 0;
    }
    if (dz < dx) {
        dx = line[1].x - line[0].x;
        dz = line[1].z - line[0].z;
        slope = dz / dx;
        base = -(slope * line[0].x) + line[0].z;
        atQ = slope * q->x + base;
        if (slope * p->x + base <= p->z) {
            if (q->z < atQ)
                return 0;
        } else {
            if (atQ <= q->z)
                return 0;
        }
    } else {
        dx = line[1].x - line[0].x;
        dz = line[1].z - line[0].z;
        slope = dx / dz;
        base = -(slope * line[0].z) + line[0].x;
        atQ = slope * q->z + base;
        if (slope * p->z + base <= p->x) {
            if (q->x < atQ)
                return 0;
        } else {
            if (atQ <= q->x)
                return 0;
        }
    }
    return 1;
}

/* the height of a triangle at a point; 0 if it stands too steep */
s32 FldRainTriHeight(NJS_VECTOR *tri, NJS_VECTOR *at, f32 *height) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 length;

    ax = tri[1].x - tri[0].x;
    ay = tri[1].y - tri[0].y;
    az = tri[1].z - tri[0].z;
    bx = tri[2].x - tri[0].x;
    by = tri[2].y - tri[0].y;
    nx = (ay * (tri[2].z - tri[0].z)) - (az * by);
    nz = (ax * by) - (ay * bx);
    ny = (az * bx) - (ax * (tri[2].z - tri[0].z));
    length = njSqrt(nx * nx + ny * ny + nz * nz);
    if (ny == 0.0f || length == 0.0f) {
        return 0;
    }
    /* too steep: more than 80 degrees */
    if (__builtin_fabsf(ny / length) < 0.1736) {
        return 0;
    }
    *height = ((((-nx) * (at->x - tri[0].x)) - (nz * (at->z - tri[0].z))) / ny) + tri[0].y;
    return 1;
}

/* the corners of a splash that jumps up, turned to the camera */
void FldRainDropQuadBuild(void) {
    FieldCamera *cam;
    NJS_VECTOR turned;
    NJS_VECTOR tilted;
    s32 i;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosYaw;
    f32 sinYaw;

    cam = CamGet();
    gFldRainSplashCorners[0].x = -32.0f;
    gFldRainSplashCorners[0].y = 64.0f;
    gFldRainSplashCorners[0].z = 0.0f;
    gFldRainSplashCorners[1].x = -32.0f;
    gFldRainSplashCorners[1].y = 0.0f;
    gFldRainSplashCorners[1].z = 0.0f;
    gFldRainSplashCorners[2].x = 32.0f;
    gFldRainSplashCorners[2].y = 64.0f;
    gFldRainSplashCorners[2].z = 0.0f;
    gFldRainSplashCorners[3].x = 32.0f;
    gFldRainSplashCorners[3].y = 0.0f;
    gFldRainSplashCorners[3].z = 0.0f;
    cosPitch = njCos(-cam->pitch);
    sinPitch = njSin(-cam->pitch);
    cosYaw = njCos(cam->yaw);
    sinYaw = njSin(cam->yaw);
    for (i = 0; i < 4; i++) {
        tilted.x = gFldRainSplashCorners[i].x;
        tilted.y = gFldRainSplashCorners[i].y * cosPitch - gFldRainSplashCorners[i].z * sinPitch;
        tilted.z = gFldRainSplashCorners[i].y * sinPitch + gFldRainSplashCorners[i].z * cosPitch;
        turned.x = tilted.x * cosYaw + tilted.z * sinYaw;
        turned.y = tilted.y;
        turned.z = -(tilted.x * sinYaw) + tilted.z * cosYaw;
        gFldRainSplashCorners[i].x = turned.x;
        gFldRainSplashCorners[i].y = turned.y;
        gFldRainSplashCorners[i].z = turned.z;
    }
}

/* the offset is given with y down */
void FldLensFlareGet(u16 *mask, u16 *on, f32 *setup, LensFlareOffset *offset) {
    *mask = gFldLensFlareMask;
    *on = gFldLensFlareOn;
    setup[LENS_FLARE_SCALE] = gFldLensFlareScale;
    setup[LENS_FLARE_DEFAULT_DISTANCE] = gFldLensFlareDefaultDistance;
    setup[LENS_FLARE_DISTANCE] = gFldLensFlareDistance;
    setup[LENS_FLARE_ANGLE] = gFldLensFlareAngle;
    offset->x = gFldLensFlareOffset.x;
    offset->y = -gFldLensFlareOffset.y;
}

s16 FldLensFlareGetLevel(void) {
    return gFldLensFlareLevel;
}

s16 FldLensFlareSetLevel(s16 level) {
    if (level < 0) {
        gFldLensFlareLevel = 0;
    } else if (level >= 0x100) {
        gFldLensFlareLevel = 0xFF;
    } else {
        gFldLensFlareLevel = level;
    }
    return gFldLensFlareLevel;
}

void FldLensFlareSetMask(s16 value) {
    gFldLensFlareMask = value;
}

void FldLensFlareSetOn(s32 on) {
    gFldLensFlareOn = on & 1;
}

/* places the light by angle and distance, unless FldLensFlareSetOffset does it (gFldLensFlareOn) */
void FldLensFlareSet(f32 *setup) {
    f32 cosine;
    f32 sine;
    f32 zero;

    if (0.0f < setup[LENS_FLARE_SCALE]) {
        gFldLensFlareScale = setup[LENS_FLARE_SCALE];
    }
    if (0.0f < setup[LENS_FLARE_DEFAULT_DISTANCE]) {
        gFldLensFlareDefaultDistance = setup[LENS_FLARE_DEFAULT_DISTANCE];
    }
    if (!(gFldLensFlareOn & 1)) {
        if (0.0f < setup[LENS_FLARE_DISTANCE]) {
            gFldLensFlareDistance = setup[LENS_FLARE_DISTANCE];
        } else {
            gFldLensFlareDistance = gFldLensFlareDefaultDistance;
        }
        if (180.0f <= setup[LENS_FLARE_ANGLE]) {
            setup[LENS_FLARE_ANGLE] -= 360.0f;
        }
        if (setup[LENS_FLARE_ANGLE] < -180.0f) {
            setup[LENS_FLARE_ANGLE] += 360.0f;
        }
        gFldLensFlareAngle = setup[LENS_FLARE_ANGLE];
        cosine = njCos((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        sine = njSin((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        zero = 0.0f;
        gFldLensFlareOffset.x = gFldLensFlareDistance * cosine - sine * zero;
        gFldLensFlareOffset.y = gFldLensFlareDistance * sine + cosine * zero;
    }
}

/* places the light at a point of the screen */
void FldLensFlareSetOffset(LensFlareOffset *offset) {
    f32 x;
    f32 y;
    f32 length;
    f32 angle;

    if (gFldLensFlareOn & 1) {
        x = offset->x;
        y = -offset->y;
        gFldLensFlareOffset.x = x;
        gFldLensFlareOffset.y = y;
        length = njSqrt((x * x) + (y * y));
        if (length != 0.0f) {
            angle = x / length;
            angle = acosf(angle);
            angle = (((s32) ((angle * 65536.0) / 6.283184)) * 360.0) / 65536.0;
            if (0.0f <= y) {
                angle = -angle;
            }
        } else {
            /* the distance taken for an angle (looks unintended) */
            angle = gFldLensFlareDistance;
        }
        gFldLensFlareDistance = length;
        gFldLensFlareAngle = angle;
    }
}

void FldLensFlareGetColor(s32 number, LensFlarePart *out) {
    number &= 7;
    out->size = gFldLensFlareColors[number].size;
    out->distance = gFldLensFlareColors[number].distance;
    out->alpha = gFldLensFlareColors[number].alpha;
    out->flags = gFldLensFlareColors[number].flags;
}

void FldLensFlareSetColor(s32 number, LensFlarePart *part) {
    number &= 7;
    if (part->size > 0) {
        gFldLensFlareColors[number].size = part->size;
    }
    gFldLensFlareColors[number].distance = part->distance;
    if (part->alpha < 0) {
        gFldLensFlareColors[number].alpha = 0;
    } else if (part->alpha >= 0x100) {
        gFldLensFlareColors[number].alpha = 0xFF;
    } else {
        gFldLensFlareColors[number].alpha = part->alpha;
    }
    gFldLensFlareColors[number].flags = part->flags & 1;
}

void FldLensFlareDraw(void) {
    SplashVertex quad[4];
    f32 cosine;
    f32 sine;
    f32 scale;
    f32 fade;
    s32 i;
    LensFlarePart *flare;

    if (gFldLensFlareMask != 0) {
        cosine = SLOT_AS_INT(njCos)(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        sine = SLOT_AS_INT(njSin)(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        scale = (gFldLensFlareDistance / gFldLensFlareDefaultDistance) * gFldLensFlareScale;
        quad[0].z = 4.0f;
        quad[0].u = 0.0f;
        quad[0].v = 0.0f;
        quad[1].z = 4.0f;
        quad[1].u = 0.0f;
        quad[1].v = 1.0f;
        quad[2].z = 4.0f;
        quad[2].u = 1.0f;
        quad[2].v = 0.0f;
        quad[3].z = 4.0f;
        quad[3].u = 1.0f;
        quad[3].v = 1.0f;
        SLOT_AS_INT(njColorBlendingMode)(1, 0xA);
        fade = gFldLensFlareLevel / 255.0f;
        for (i = 0; i < 8; i++) {
            f32 distance;
            f32 x;
            f32 y;
            f32 half;
            s32 color;

            if ((gFldLensFlareMask >> i) & 1) {
                flare = &gFldLensFlareColors[i];
                if (flare->flags & LENS_FLARE_NEARER) {
                    distance = flare->distance / scale;
                } else {
                    distance = flare->distance * scale;
                }
                x = (distance * cosine) - (sine * 0.0f);
                x += 319.0f;
                y = (distance * sine) + (cosine * 0.0f);
                y += 239.0f;
                half = flare->size;
                color = flare->alpha * fade;
                color = (color << 24) + 0xFFFFFF;
                quad[0].x = x - half;
                quad[0].y = y - half;
                quad[0].color = color;
                quad[1].x = x - half;
                quad[1].y = y + half;
                quad[1].color = color;
                quad[2].x = x + half;
                quad[2].y = y - half;
                quad[2].color = color;
                quad[3].x = x + half;
                quad[3].y = y + half;
                quad[3].color = color;
                SLOT_AS_INT(njDrawTexture)(quad, 4, 0x2002 + i, 1);
            }
        }
        SLOT_AS_INT(njColorBlendingMode)(0, 8);
        SLOT_AS_INT(njColorBlendingMode)(1, 6);
    }
}

void FldRainDraw(void) {
    SplashVertex v[4];
    s32 drawn = 0;
    s32 i = 0;
    NJS_VECTOR *pos;

    FldRainDropQuadBuild();
    njSetTextureNumG(0x1000);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = 0x7FFFFFFF;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[1].color = 0x7FFFFFFF;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[2].color = 0x7FFFFFFF;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    v[3].color = 0x7FFFFFFF;
    for (; i < gFldRainDropCount; i++) {
        if (gFldRainDropFlags[i].active != 0) {
            pos = &gFldRainDrops[i].tail;
            v[0].x = pos->x + gFldRainSplashCorners[0].x;
            v[0].y = pos->y + gFldRainSplashCorners[0].y;
            v[0].z = pos->z + gFldRainSplashCorners[0].z;
            v[1].x = pos->x + gFldRainSplashCorners[1].x;
            v[1].y = pos->y + gFldRainSplashCorners[1].y;
            v[1].z = pos->z + gFldRainSplashCorners[1].z;
            v[2].x = pos->x + gFldRainSplashCorners[2].x;
            v[2].y = pos->y + gFldRainSplashCorners[2].y;
            v[2].z = pos->z + gFldRainSplashCorners[2].z;
            v[3].x = pos->x + gFldRainSplashCorners[3].x;
            v[3].y = pos->y + gFldRainSplashCorners[3].y;
            v[3].z = pos->z + gFldRainSplashCorners[3].z;
            drawn++;
            njDrawTexture3D(v, 4, 0);
            if (drawn >= 0x11) {
                break;
            }
        }
    }
}
