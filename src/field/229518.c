#include "common.h"
#include "ninja.h"
#include "slots.h"

typedef struct {
    f32 x1, y1;
    f32 x2, y2;
    f32 u1, v1;
    f32 u2, v2;
} NJS_QUAD_TEXTURE;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    NJS_COLOR color;
} NJS_TEXTURE_VTX;

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    u8 flags;
    u8 pad1;
    s8 frame;
    u8 pad3;
    NJS_VECTOR pos;
    NJS_VECTOR speed;
    f32 size;
    f32 life;
} Particle;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[6];
    s16 count;
    s16 growTime;
    s16 fadeTime;
    u8 pad12[0x2A];
    f32 y;
    u8 pad40[0x1C];
    f32 alpha;
    f32 startSize;
    f32 endAlpha;
    f32 shadowY;
    u8 pad6C[4];
    s32 texture;
    u8 pad74[0x48];
    Particle *particles;
} Emitter;

typedef struct {
    s32 count;
    Emitter *entries;
} EmitterTable;

typedef struct {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    f32 cx;
    f32 cy;
    f32 zoom;
    u8 pad1C[0x10];
    f32 aspect;
} View;

extern View gFieldDisplay;
extern f32 gCamZoom;
extern EmitterTable *gParticleEmitterList;
extern NJS_TEXTURE_VTX *gFieldWorkBuffer;
extern void MtxTransformFull(Vec4 *, Vec4 *);
extern s32 FogIsOn(void);

/* draws every emitter's particles as sprites, and shadows on the ground below them */
void ParticleDrawQuads(void) {
    Vec4 pos;
    NJS_QUAD_TEXTURE quad;
    Emitter *emitter;
    Particle *p;
    NJS_TEXTURE_VTX *v;
    f32 distance, cx, cy, aspect, zoom;
    f32 size, alpha, scale, x, y, z;
    f32 x1, x2, z1, z2;
    f32 near, persp;
    s32 count;
    s32 color;
    s32 alive;
    s32 i, j;

    count = gParticleEmitterList->count;
    aspect = gFieldDisplay.aspect;
    distance = gFieldDisplay.distance;
    cx = gFieldDisplay.cx;
    zoom = gCamZoom;
    cy = gFieldDisplay.cy;
    quad.u1 = 0.0f;
    quad.v1 = 0.0f;
    quad.u2 = 1.0f;
    quad.v2 = 1.0f;
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(1);
    (*(void (**)(s32)) njTextureClampSlot)(2);
    for (i = 0; i < count; i++) {
        emitter = &gParticleEmitterList->entries[i];
        if (!(emitter->flags & 0x10)) {
            continue;
        }
        if (emitter->flags & 4) {
            njColorBlendingMode(1, 10);
        } else {
            njColorBlendingMode(1, 6);
        }
        alive = 0;
        for (j = 0; j < emitter->count; j++) {
            p = &emitter->particles[j];
            if (p->flags & 1) {
                alive = 1;
                break;
            }
        }
        if (!alive) {
            continue;
        }
        njQuadTextureStart(1);
        for (j = 0; j < emitter->count; j++) {
            p = &emitter->particles[j];
            if (p->flags & 1) {
                size = p->size;
                alpha = emitter->alpha;
                if (p->life <= emitter->fadeTime) {
                    alpha = emitter->endAlpha + p->life * ((alpha - emitter->endAlpha) / emitter->fadeTime);
                }
                (*(void (**)(s32, s32)) njSetQuadTextureGSlot)(emitter->texture + p->frame,
                                                               ((s32) (alpha * 255.0f) << 24) | 0xFFFFFF);
                scale = 1.0f;
                if (p->life <= emitter->growTime) {
                    scale = emitter->startSize + p->life * ((1.0f - emitter->startSize) / emitter->growTime);
                }
                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                size *= scale;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                pos.w = 1.0f;
                MtxTransformFull(&pos, &pos);
                x = pos.x;
                y = pos.y;
                z = pos.z;
                near = 1.0f / z;
                persp = near * distance * zoom;
                x = persp * x + cx;
                y = persp * aspect * y + cy;
                size *= persp;
                quad.x1 = x - size;
                quad.y1 = y - size;
                quad.x2 = x + size;
                quad.y2 = y + size;
                (*(void (**)(NJS_QUAD_TEXTURE *, f32)) thDrawQuadTextureProjectedSlot)(&quad, near);
                njQuadTextureEnd();
            }
        }
        njQuadTextureEnd();
        if (emitter->flags & 8) {
            njColorBlendingMode(1, 6);
            (*(s32(**)(s32)) njSetTextureNumGSlot)(0x31020);
            (*(void (**)(s32)) njDrawTexture3DExStartSlot)(1);
            for (j = 0; j < emitter->count; j++) {
                p = &emitter->particles[j];
                if (p->flags & 1) {
                    size = p->size;
                    alpha = emitter->alpha;
                    if (p->life <= emitter->fadeTime) {
                        alpha =
                            emitter->endAlpha + p->life * ((alpha - emitter->endAlpha) / emitter->fadeTime);
                    }
                    color = ((s32) (alpha * 128.0f) << 24) + 0xFFFFFF;
                    near = size;
                    x = p->pos.x;
                    z = p->pos.z;
                    y = emitter->y + emitter->shadowY;
                    x1 = x - near;
                    z1 = z - near;
                    x2 = x + near;
                    z2 = z + near;
                    v = gFieldWorkBuffer;
                    v->x = x1;
                    v->y = y;
                    v->z = z1;
                    v->u = 0.0f;
                    v->v = 0.0f;
                    v->color.color = color;
                    v++;
                    v->x = x1;
                    v->y = y;
                    v->z = z2;
                    v->u = 0.0f;
                    v->v = 1.0f;
                    v->color.color = color;
                    v++;
                    v->x = x2;
                    v->y = y;
                    v->z = z1;
                    v->u = 1.0f;
                    v->v = 0.0f;
                    v->color.color = color;
                    v++;
                    v->x = x2;
                    v->y = y;
                    v->z = z2;
                    v->u = 1.0f;
                    v->v = 1.0f;
                    v->color.color = color;
                    (*(void (**)(NJS_TEXTURE_VTX *, s32)) njDrawTexture3DExSetDataSlot)(v - 3, 4);
                }
            }
            (*(void (**)(void)) njDrawTexture3DExEndSlot)();
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
