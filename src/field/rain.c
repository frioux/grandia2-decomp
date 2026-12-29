/*
 * Rain (drops, splashes and the ground triangles they land on) and the lens
 * flare.
 */

#include "common.h"
#include "ninja.h"
#include "slots.h"
#include "field_camera.h"

#define DrawLines(lines, count, mode)                                                                        \
    (*(void (**)(RainLines *, s32, s32)) njDrawLine3DSlot)(lines, count, mode)
#define DrawSplash(vertices) (*(void (**)(SplashVertex *, s32)) njDrawTexture3DExSetDataSlot)(vertices, 4)

typedef struct {
    u8 pad0[4];
    f32 top;
    f32 bottom;
    f32 unkC;
    f32 density;
    f32 x;
    f32 spacing;
    f32 z;
    f32 speed;
    f32 frames;
} S2226B0;

typedef struct {
    u8 pad0[0x44];
    f32 position[3];
} S2226B0Camera;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249768;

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
    u8 pad0[0x2C];
    void *node;
    u8 pad30[2];
    u16 flags;
} RainModel;

typedef struct {
    s32 count;
    RainModel *models[1];
} RainModelTable;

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

typedef struct {
    s16 v[3];
    s16 pad6;
    f32 plane[3];
} RoofTriangle;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec223830;

typedef struct {
    Vec223830 prev;
    Vec223830 pos;
} S23B184;

typedef struct {
    u8 pad0[0x44];
    f32 x;
    f32 y;
    f32 z;
} S223830Cam;

typedef struct {
    u8 active;
    u8 pad1[7];
} S23B188;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S2238F8_temp_v0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
} S2238F8_temp_v1;

typedef struct {
    u8 active;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    f32 x;
    f32 y;
    f32 z;
} S23B18C;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec223958;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x4];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
} S223B30_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9[0x3];
    u8 unkC;
    u8 padD[0x3];
    u8 unk10;
    u8 pad11[0x3];
    u8 unk14;
} S223CC0_arg0;

typedef struct {
    s16 type;
    s16 size;
    s16 offset;
    s16 count;
    f32 data[1];
} VertexChunk;

typedef struct {
    VertexChunk *vertices;
    s16 *strips;
    f32 centre[3];
    f32 radius;
} RoofModel;

typedef struct RoofNode {
    s16 flags;
    s16 pad2;
    s32 state;
    union {
        RoofModel *model;
        struct RoofNode *link;
    } u;
    u8 padC[0x24];
    struct RoofNode *child;
    struct RoofNode *next;
    u16 command;
    u16 unk3A;
} RoofNode;

typedef struct {
    f32 x, y, z;
} RoofVertex;

typedef struct {
    s16 v[3];
    s16 pad;
    f32 cx;
    f32 cz;
    f32 radius;
} S224140Tri;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S224140Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S224458Vec;

typedef struct {
    f32 x;
    f32 z;
} S224458Point;

typedef struct {
    f32 x;
    f32 y;
} Point2;

typedef struct {
    Point2 from;
    Point2 to;
} Line2;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} S224838Vec;

typedef struct {
    u8 pad0[0x54];
    s32 pitch;
    s32 yaw;
} S212DB8;

typedef struct {
    f32 unk0;
    f32 unk4;
} S224B10_arg3;

typedef struct {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
} S224BE8;

typedef struct  {
    f32 x;
    f32 z;
} S23B210;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} S23B218;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} S224F30;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    s32 colour;
} S224FC0Vertex;

typedef struct  {
    s16 size;
    s16 distance;
    s16 alpha;
    u16 flags;
} S224FC0Flare;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} S2252C8Vert;

typedef struct {
    s8 active;
    u8 pad1[7];
} S23B1882;

typedef struct {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
} S23B1842;

extern f32 gFldRainCameraYaw;
extern FieldCamera camField;
extern NJS_VECTOR gFldRainPrevLookAt;
extern RainDrop *gFldRainDrops;
extern RainDropState *gFldRainDropStates;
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
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern FieldCamera *CamGet(void);
extern RainModelTable *fldModelTable;
extern f32 gFldRainDropAccum;
extern f32 gFldRainSplashAccum;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainCameraMode;
extern RoofVertex *gFldRainVerts;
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
extern f32 gFldRainVelocityY;
extern f32 gFldRainVelocityZ;
extern u16 gFldLensFlareMask;
extern u16 gFldLensFlareOn;
extern f32 gFldLensFlareScale;
extern f32 gFldLensFlareDefaultDistance;
extern f32 gFldLensFlareDistance;
extern f32 gFldLensFlareAngle;
extern s32 gFldLensFlareOffset;
extern s16 gFldLensFlareLevel;
extern S23B218 gFldLensFlareParts[8];

void FldRainDropSpawn(s32 i);
void FldRainDropKill(s32 arg0);
void FldRainSplashSpawn(s32 i);
void FldRainSplashKill(s32 arg0);
void FldRainTrisGather(RoofNode *node);
void FldRainTrisBounds(void);
s32 FldRainGroundHeight(S224140Vec *at, f32 *height);
s32 FldRainTriContains(S224458Vec *v, S224458Vec *at);
s32 FldRainTriSideTest(Line2 *line, Point2 *p, Point2 *q);
s32 FldRainTriHeight(S224838Vec *tri, S224838Vec *at, f32 *height);
void FldRainSplashQuadBuild(void);
void FldRainDrawDropSplashes(void);

void FldRainStart(S2226B0 *obj) {
    s32 count;
    s32 drops;
    s32 i;
    void *splashes;
    S2226B0Camera *camera;

    if (gFldRainDropCount > 0) {
        return;
    }
    count = (s32) (*(f32(**)(f32)) ceilf_3Slot)(
        (*(f32(**)(f32)) ceilf_3Slot)(__builtin_fabsf((obj->bottom - obj->top) / obj->spacing)) *
        obj->density);
    gFldRainSplashRate = obj->density * 0.2f + 0.1f;
    drops = gFldRainSplashRate * 32.0f;
    gFldRainDrops = FieldHeapAlloc(count * 0x18);
    gFldRainDropStates = FieldHeapAlloc(count * 8);
    gFldRainSplashes = splashes = FieldHeapAlloc(drops * 16);
    if (gFldRainDrops == NULL || gFldRainDropStates == NULL || splashes == NULL) {
        if (gFldRainSplashes != NULL) {
            FieldHeapFree(gFldRainSplashes);
            gFldRainSplashes = NULL;
        }
        if (gFldRainDropStates != NULL) {
            FieldHeapFree(gFldRainDropStates);
            gFldRainDropStates = NULL;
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
    gFldRainSpawnHeight = obj->top;
    gFldRainFloorHeight = obj->bottom;
    gFldRainSpread = obj->unkC;
    gFldRainDropRate = obj->density;
    ((f32 *) &gFldRainVelocity)[0] = obj->x;
    ((f32 *) &gFldRainVelocity)[1] = obj->spacing;
    ((f32 *) &gFldRainVelocity)[2] = obj->z;
    gFldRainStreakLength = obj->speed;
    gFldRainSplashMode = obj->frames;
    gFldRainSplashCount = drops;
    camera = ((S2226B0Camera * (*)(void)) CamGet)();
    (*(S249768 *) &gFldRainPrevLookAt).x = camera->position[0];
    (*(S249768 *) &gFldRainPrevLookAt).y = camera->position[1];
    (*(S249768 *) &gFldRainPrevLookAt).z = camera->position[2];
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
        if (gFldRainDropStates[i].active) {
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
                gFldRainDropStates[i].alpha = length;
                length = scale;
            } else {
                length = camField.dist / length;
                gFldRainDropStates[i].alpha = length;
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
        if (!gFldRainDropStates[i].active) {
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
    gFldRainVerts = FieldHeapAlloc(0x3000);
    gFldRainTris = FieldHeapAlloc(0x5000);
    if (gFldRainVerts != NULL && gFldRainTris != NULL) {
        gFldRainVertexCount = 0;
        gFldRainTriCount = 0;
        for (j = 0; j < fldModelTable->count; j++) {
            if (fldModelTable->models[j]->flags & 1) {
                FldRainTrisGather(fldModelTable->models[j]->node);
            }
        }
        FldRainTrisBounds();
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
    NJS_VECTOR *vertex;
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
    colors = FieldHeapAlloc(gFldRainDropCount * 8);
    if (colors == NULL) {
        return;
    }
    for (i = 0; i < gFldRainDropCount; i++) {
        pair = &colors[i];
        headColor = head + ((s32) (gFldRainHeadAlpha * gFldRainDropStates[i].alpha) << 24);
        tailColor = tail + ((s32) (gFldRainTailAlpha * gFldRainDropStates[i].alpha) << 24);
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
            FldRainDrawDropSplashes();
        }
    } else {
        njColorBlendingMode(1, 10);
        DrawLines(&lines, gFldRainDropCount, 0x40);
        if (gFldRainQuadsOn == 1) {
            FldRainDrawDropSplashes();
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
    if (gFldRainSplashMode & 2) {
        FldRainSplashQuadBuild();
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
            if (gFldRainSplashMode & 1) {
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
            if (gFldRainSplashMode & 2) {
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
        tri = (RoofTriangle *) (i * sizeof(RoofTriangle) + (s32) gFldRainTris);
        a = tri->v[0];
        b = tri->v[1];
        c = tri->v[2];
        if (a >= gFldRainVertexCount || b >= gFldRainVertexCount || c >= gFldRainVertexCount) {
            break;
        }
        points[0].x = (*(NJS_VECTOR * *) &gFldRainVerts)[a].x;
        points[0].y = (*(NJS_VECTOR * *) &gFldRainVerts)[a].y + 1.0f;
        points[0].z = (*(NJS_VECTOR * *) &gFldRainVerts)[a].z;
        points[1].x = (*(NJS_VECTOR * *) &gFldRainVerts)[b].x;
        points[1].y = (*(NJS_VECTOR * *) &gFldRainVerts)[b].y + 1.0f;
        points[1].z = (*(NJS_VECTOR * *) &gFldRainVerts)[b].z;
        points[2].x = (*(NJS_VECTOR * *) &gFldRainVerts)[c].x;
        points[2].y = (*(NJS_VECTOR * *) &gFldRainVerts)[c].y + 1.0f;
        points[2].z = (*(NJS_VECTOR * *) &gFldRainVerts)[c].z;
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
        FieldHeapFree((void *)(*(s32 *) &gFldRainSplashes));
        FieldHeapFree((*(S23B188 * *) &gFldRainDropStates));
        FieldHeapFree((*(S23B184 * *) &gFldRainDrops));
        (*(s32 *) &gFldRainSplashes) = 0;
        (*(S23B188 * *) &gFldRainDropStates) = 0;
        (*(S23B184 * *) &gFldRainDrops) = 0;
        (*(s32 *) &gFldRainDropAccum) = 0;
        gFldRainDropCount = 0;
        gFldRainSplashCount = 0;
        gFldRainVertexCount = 0;
        gFldRainTriCount = 0;
    }
}

void FldRainDropSpawn(s32 i) {
    S223830Cam *cam = ((S223830Cam * (*)(void)) CamGet)();
    S23B184 *e;
    Vec223830 *pos;

    (*(S23B188 * *) &gFldRainDropStates)[i].active = 1;
    e = &(*(S23B184 * *) &gFldRainDrops)[i];
    pos = &e->pos;
    e->pos.x = cam->x + OccRandSpread(gFldRainSpread);
    pos->y = cam->y + gFldRainSpawnHeight;
    pos->z = cam->z + OccRandSpread(gFldRainSpread);
    e->prev.x = e->pos.x;
    e->prev.y = pos->y;
    e->prev.z = pos->z;
}

void FldRainDropKill(s32 arg0) {
    S2238F8_temp_v0 *temp_v0;
    S2238F8_temp_v1 *temp_v1;
    *((u8 *) ((arg0 * 8) + (*(s32 *) &gFldRainDropStates))) = 0;
    temp_v0 = (*(s32 *) &gFldRainDrops) + (arg0 * 0x18);
    temp_v0->unkC = -8000.0f;
    temp_v1 = (u8 *) temp_v0 + 0xC;
    temp_v1->unk8 = -8000.0f;
    temp_v1->unk4 = -8000.0f;
    temp_v0->unk0 = (f32) (temp_v0->unkC);
    temp_v0->unk4 = (f32) (temp_v1->unk4);
    temp_v0->unk8 = (f32) (temp_v1->unk8);
}

void FldRainSplashSpawn(s32 i) {
    S23B18C *e = &(*(S23B18C * *) &gFldRainSplashes)[i];
    S223830Cam *cam;
    Vec223958 pos;
    f32 ground[4];

    e->unk1 = 0;
    e->unk2 = 0;
    e->active = 1;
    e->unk3 = 4;
    cam = ((S223830Cam * (*)(void)) CamGet)();
    pos.x = cam->x + OccRandSpread(gFldRainSpread);
    pos.y = cam->y;
    pos.z = cam->z + OccRandSpread(gFldRainSpread);
    if (FldRainGroundHeight(&pos, ground) == 1) {
        e->x = pos.x;
        e->y = ground[0] + 1.0f;
        e->z = pos.z;
    } else {
        e->active = 0;
    }
}

void FldRainSplashKill(s32 arg0) {
    s32 temp_new;
    temp_new = arg0 * 0x10;
    *((*(u8 * *) &gFldRainSplashes) + temp_new) = 0;
}

void FldRainGetSetup(f32 *out, f32 *out2) {
    out[0] = gFldRainDropCount;
    out[1] = gFldRainSpawnHeight;
    out[2] = gFldRainFloorHeight;
    out[3] = gFldRainSpread;
    out[4] = gFldRainDropRate;
    out[5] = ((f32 *) &gFldRainVelocity)[0];
    out[6] = ((f32 *) &gFldRainVelocity)[1];
    out[7] = ((f32 *) &gFldRainVelocity)[2];
    out[8] = gFldRainStreakLength;
    out[9] = gFldRainSplashCount;
    out[10] = gFldRainSplashRate;
    out[11] = gFldRainTriCull;
    out[12] = gFldRainShowRoofs;
    out[13] = gFldRainSplashMode;
    out[14] = gFldRainQuadsOn;
    out2[0] = gFldRainVertexCount;
    out2[1] = gFldRainTriCount;
}

void FldRainSetSetup(S223B30_arg0 *arg0, s32 arg1) {
    if (arg1 & 2) {
        gFldRainSpawnHeight = (arg0->unk4);
    }
    if (arg1 & 4) {
        gFldRainFloorHeight = (arg0->unk8);
    }
    if (arg1 & 8) {
        gFldRainSpread = (arg0->unkC);
    }
    if (arg1 & 0x10) {
        gFldRainDropRate = (arg0->unk10);
    }
    if (arg1 & 0x20) {
        (*(f32 *) &gFldRainVelocity) = (arg0->unk14);
    }
    if (arg1 & 0x40) {
        gFldRainVelocityY = (arg0->unk18);
    }
    if (arg1 & 0x80) {
        gFldRainVelocityZ = (arg0->unk1C);
    }
    if (arg1 & 0x100) {
        gFldRainStreakLength = (arg0->unk20);
    }
    if (arg1 & 0x400) {
        gFldRainSplashRate = (arg0->unk28);
    }
    if (arg1 & 0x800) {
        gFldRainTriCull = (s32) (arg0->unk2C) & 1;
    }
    if (arg1 & 0x1000) {
        gFldRainShowRoofs = (s32) (arg0->unk30) & 1;
    }
    if (arg1 & 0x2000) {
        gFldRainSplashMode = (s32) (arg0->unk34) & 3;
    }
    if (arg1 & 0x4000) {
        gFldRainQuadsOn = (s32) (arg0->unk38) & 1;
    }
}

void FldRainGetLook(s32 *out) {
    out[0] = gFldRainCameraMode;
    out[1] = gFldRainAdditive;
    out[2] = gFldRainHeadAlpha;
    out[3] = gFldRainTailAlpha;
    out[4] = gFldRainHeadShade;
    out[5] = gFldRainTailShade;
}

void FldRainSetLook(S223CC0_arg0 *arg0, s32 arg1) {
    if (arg1 & 1) {
        gFldRainCameraMode = arg0->unk0 & 1;
    }
    if (arg1 & 2) {
        gFldRainAdditive = arg0->unk4 & 1;
    }
    if (arg1 & 4) {
        gFldRainHeadAlpha = (s32) arg0->unk8;
    }
    if (arg1 & 8) {
        gFldRainTailAlpha = (s32) arg0->unkC;
    }
    if (arg1 & 0x10) {
        gFldRainHeadShade = (s32) arg0->unk10;
    }
    if (arg1 & 0x20) {
        gFldRainTailShade = (s32) arg0->unk14;
    }
}

/* gathers the vertices and triangles of the model parts that rain falls on, near the camera */
void FldRainTrisGather(RoofNode *node) {
    FieldCamera *camera;
    RoofModel *model;
    RoofVertex *vertex;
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
    if (node->flags == 0x1001) {
        if (node->u.link != NULL) {
            FldRainTrisGather(node->u.link);
        }
        return;
    }
    if (node->child != NULL) {
        FldRainTrisGather(node->child);
    }
    if (node->next != NULL) {
        FldRainTrisGather(node->next);
    }
    if (!(node->unk3A & 1)) {
        return;
    }
    model = node->u.model;
    first = gFldRainVertexCount;
    if (model == NULL) {
        return;
    }
    data = (f32 *) model->vertices;
    p = model->strips;
    if (data == NULL || p == NULL) {
        return;
    }
    type = ((VertexChunk *) data)->type;
    count = ((VertexChunk *) data)->count;
    if (type != 0x29 && type != 0x2A) {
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
        vertex = (RoofVertex *) (gFldRainVertexCount * sizeof(RoofVertex) + (s32) gFldRainVerts);
        vertex->x = *data++;
        vertex->y = *data++;
        vertex->z = *data;
        gFldRainVertexCount++;
        if (gFldRainVertexCount >= 0x400) {
            break;
        }
        if (type == 0x29) {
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
            case 0x4000:
                extra = 1;
                break;
            }
            for (j = 0; j < strips; j++) {
                len = *p++;
                len = len > -1 ? len : -len;
                if (gFldRainTriCount + len - 2 >= 0x400) {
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

void FldRainTrisBounds(void) {
    S224140Vec p[3];
    S224140Tri *tri;
    f32 cx;
    f32 cz;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    for (i = 0; i < gFldRainTriCount; i++) {
        tri = &(*(S224140Tri * *) &gFldRainTris)[i];
        for (j = 0; j < 3; j++) {
            S224140Vec *v = &(*(S224140Vec * *) &gFldRainVerts)[tri->v[j]];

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

s32 FldRainGroundHeight(S224140Vec *at, f32 *height) {
    S224140Vec p[3];
    f32 y;
    S224140Tri *tri;
    f32 dx;
    f32 dz;
    f32 reach;
    s32 found = 0;
    s32 i;
    s32 j;

    for (i = 0; i < gFldRainTriCount; i++) {
        tri = &(*(S224140Tri * *) &gFldRainTris)[i];
        for (j = 0; j < 3; j++) {
            S224140Vec *v = &(*(S224140Vec * *) &gFldRainVerts)[tri->v[j]];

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

s32 FldRainTriContains(S224458Vec *v, S224458Vec *at) {
    S224458Point tri[3];
    S224458Point p;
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
s32 FldRainTriSideTest(Line2 *line, Point2 *p, Point2 *q) {
    f32 dx, dy;
    double a;
    f32 slope, base;
    f32 atQ;

    a = line->to.x - line->from.x;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dx = a;
    a = line->to.y - line->from.y;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dy = a;
    if (dx == 0.0f && dy == 0.0f) {
        return 0;
    }
    if (dx == 0.0f) {
        if ((line->from.x <= p->x && line->from.x <= q->x) || (p->x < line->from.x && q->x < line->from.x))
            return 1;
        return 0;
    }
    if (dy == 0.0f) {
        if ((line->from.y <= p->y && line->from.y <= q->y) || (p->y < line->from.y && q->y < line->from.y))
            return 1;
        return 0;
    }
    if (dy < dx) {
        dx = line->to.x - line->from.x;
        dy = line->to.y - line->from.y;
        slope = dy / dx;
        base = -(slope * line->from.x) + line->from.y;
        atQ = slope * q->x + base;
        if (slope * p->x + base <= p->y) {
            if (q->y < atQ)
                return 0;
        } else {
            if (atQ <= q->y)
                return 0;
        }
    } else {
        dx = line->to.x - line->from.x;
        dy = line->to.y - line->from.y;
        slope = dx / dy;
        base = -(slope * line->from.y) + line->from.x;
        atQ = slope * q->y + base;
        if (slope * p->y + base <= p->x) {
            if (q->x < atQ)
                return 0;
        } else {
            if (atQ <= q->x)
                return 0;
        }
    }
    return 1;
}

s32 FldRainTriHeight(S224838Vec *tri, S224838Vec *at, f32 *height) {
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
    if (__builtin_fabsf(ny / length) < 0.1736) {
        return 0;
    }
    *height = ((((-nx) * (at->x - tri->x)) - (nz * (at->z - tri->z))) / ny) + tri->y;
    return 1;
}

void FldRainSplashQuadBuild(void) {
    S212DB8 *cam;
    NJS_VECTOR b;
    NJS_VECTOR a;
    s32 i;
    f32 sa;
    f32 ca;
    f32 sb;
    f32 cb;

    cam = ((S212DB8 * (*)(void)) CamGet)();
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
    sa = njCos(-cam->pitch);
    ca = njSin(-cam->pitch);
    sb = njCos(cam->yaw);
    cb = njSin(cam->yaw);
    for (i = 0; i < 4; i++) {
        a.x = gFldRainSplashCorners[i].x;
        a.y = gFldRainSplashCorners[i].y * sa - gFldRainSplashCorners[i].z * ca;
        a.z = gFldRainSplashCorners[i].y * ca + gFldRainSplashCorners[i].z * sa;
        b.x = a.x * sb + a.z * cb;
        b.y = a.y;
        b.z = -(a.x * cb) + a.z * sb;
        gFldRainSplashCorners[i].x = b.x;
        gFldRainSplashCorners[i].y = b.y;
        gFldRainSplashCorners[i].z = b.z;
    }
}

void FldLensFlareGet(u16 *arg0, u16 *arg1, void *arg2, S224B10_arg3 *arg3) {
    f32 temp_f_0;
    f32 temp_f_2;
    *arg0 = gFldLensFlareMask;
    *arg1 = gFldLensFlareOn;
    *((f32 *) (((u8 *) arg2) + 0)) = (f32) gFldLensFlareScale;
    temp_f_0 = gFldLensFlareDefaultDistance;
    temp_f_2 = gFldLensFlareDistance;
    *((f32 *) (((u8 *) arg2) + 0xC)) = (f32) gFldLensFlareAngle;
    *((f32 *) (((u8 *) arg2) + 8)) = (f32) temp_f_2;
    *((f32 *) (((u8 *) arg2) + 4)) = (f32) temp_f_0;
    arg3->unk0 = (f32) (*((f32 *) (((u8 *) (&gFldLensFlareOffset)) + 0)));
    arg3->unk4 = (f32) (-(*((f32 *) (((u8 *) (&gFldLensFlareOffset)) + 4))));
}

s16 FldLensFlareGetLevel(void) {
    return gFldLensFlareLevel;
}

s16 FldLensFlareSetLevel(s16 arg0) {
    if (arg0 < 0) {
        gFldLensFlareLevel = 0;
    } else if (arg0 >= 0x100) {
        gFldLensFlareLevel = 0xFF;
    } else {
        gFldLensFlareLevel = arg0;
    }
    return gFldLensFlareLevel;
}

void FldLensFlareSetMask(s16 value) {
    (*(s16 *) &gFldLensFlareMask) = value;
}

void FldLensFlareSetOn(s32 arg0) {
    gFldLensFlareOn = arg0 & 1;
}

void FldLensFlareSet(S224BE8 *in) {
    f32 c;
    f32 s;
    f32 zero;

    if (0.0f < in->x) {
        gFldLensFlareScale = in->x;
    }
    if (0.0f < in->z) {
        gFldLensFlareDefaultDistance = in->z;
    }
    if (!(gFldLensFlareOn & 1)) {
        if (0.0f < in->length) {
            gFldLensFlareDistance = in->length;
        } else {
            gFldLensFlareDistance = gFldLensFlareDefaultDistance;
        }
        if (180.0f <= in->angle) {
            in->angle -= 360.0f;
        }
        if (in->angle < -180.0f) {
            in->angle += 360.0f;
        }
        gFldLensFlareAngle = in->angle;
        c = njCos((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        s = njSin((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        zero = 0.0f;
        ((f32 *) &gFldLensFlareOffset)[0] = gFldLensFlareDistance * c - s * zero;
        ((f32 *) &gFldLensFlareOffset)[1] = gFldLensFlareDistance * s + c * zero;
    }
}

void FldLensFlareSetOffset(S23B210 *in) {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
    if (gFldLensFlareOn & 1) {
        x = in->x;
        z = -in->z;
        (*(S23B210 *) &gFldLensFlareOffset).x = x;
        (*(S23B210 *) &gFldLensFlareOffset).z = z;
        length = njSqrt((x * x) + (z * z));
        if (length != 0.0f) {
            angle = x / length;
            angle = acosf(angle);
            angle = (((s32) ((angle * 65536.0) / 6.283184)) * 360.0) / 65536.0;
            if (0.0f <= z) {
                angle = -angle;
            }
        } else {
            angle = gFldLensFlareDistance;
        }
        gFldLensFlareDistance = length;
        gFldLensFlareAngle = angle;
    }
}

void FldLensFlareGetPart(s32 arg0, u16 *arg1) {
    arg0 &= 7;
    arg1[0] = gFldLensFlareParts[arg0].unk0;
    arg1[1] = gFldLensFlareParts[arg0].unk2;
    arg1[2] = gFldLensFlareParts[arg0].unk4;
    arg1[3] = gFldLensFlareParts[arg0].unk6;
}

void FldLensFlareSetPart(s32 arg0, S224F30 *arg1) {
    arg0 &= 7;
    if (arg1->x > 0) {
        gFldLensFlareParts[arg0].unk0 = arg1->x;
    }
    gFldLensFlareParts[arg0].unk2 = arg1->y;
    if (arg1->z < 0) {
        gFldLensFlareParts[arg0].unk4 = 0;
    } else if (arg1->z >= 0x100) {
        gFldLensFlareParts[arg0].unk4 = 0xFF;
    } else {
        gFldLensFlareParts[arg0].unk4 = arg1->z;
    }
    gFldLensFlareParts[arg0].unk6 = arg1->w & 1;
}

void FldLensFlareDraw(void) {
    S224FC0Vertex quad[4];
    f32 sine;
    f32 cosine;
    f32 scale;
    f32 fade;
    s32 i;
    S224FC0Flare *flare;

    if ((*(s16 *) &gFldLensFlareMask) != 0) {
        sine = ((f32 (*)(s32)) (*((s32 *) 0x100598)))(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        cosine = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(((-gFldLensFlareAngle) * 65536.0) / 360.0);
        scale = (gFldLensFlareDistance / gFldLensFlareDefaultDistance) * gFldLensFlareScale;
        quad[0].z = 4.0f;
        quad[0].s = 0.0f;
        quad[0].t = 0.0f;
        quad[1].z = 4.0f;
        quad[1].s = 0.0f;
        quad[1].t = 1.0f;
        quad[2].z = 4.0f;
        quad[2].s = 1.0f;
        quad[2].t = 0.0f;
        quad[3].z = 4.0f;
        quad[3].s = 1.0f;
        quad[3].t = 1.0f;
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 0xA);
        fade = gFldLensFlareLevel / 255.0f;
        for (i = 0; i < 8; i++) {
            f32 r;
            f32 x;
            f32 y;
            f32 h;
            s32 colour;

            if (((*(s16 *) &gFldLensFlareMask) >> i) & 1) {
                flare = &((S224FC0Flare *) &gFldLensFlareParts)[i];
                if (flare->flags & 1) {
                    r = flare->distance / scale;
                } else {
                    r = flare->distance * scale;
                }
                x = (r * sine) - (cosine * 0.0f);
                x += 319.0f;
                y = (r * cosine) + (sine * 0.0f);
                y += 239.0f;
                h = flare->size;
                colour = flare->alpha * fade;
                colour = (colour << 24) + 0xFFFFFF;
                quad[0].x = x - h;
                quad[0].y = y - h;
                quad[0].colour = colour;
                quad[1].x = x - h;
                quad[1].y = y + h;
                quad[1].colour = colour;
                quad[2].x = x + h;
                quad[2].y = y - h;
                quad[2].colour = colour;
                quad[3].x = x + h;
                quad[3].y = y + h;
                quad[3].colour = colour;
                ((void (*)(S224FC0Vertex *, s32, s32, s32)) (*((s32 *) 0x10061C)))(quad, 4, 0x2002 + i, 1);
            }
        }
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 6);
    }
}

void FldRainDrawDropSplashes(void) {
    S2252C8Vert v[4];
    s32 drawn = 0;
    s32 i = 0;

    NJS_VECTOR *pos;

    FldRainSplashQuadBuild();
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
        if ((*(S23B1882 * *) &gFldRainDropStates)[i].active != 0) {
            pos = (NJS_VECTOR *)&(*(S23B1842 * *) &gFldRainDrops)[i].x;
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
