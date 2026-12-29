/*
 * Particle emitters and their particles.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_camera.h"
#include "field_heap.h"
#include "field_msg.h"
#include "field_particle.h"
#include "field_parts.h"
#include "field_screen.h"
#include "ninja.h"
#include "slots.h"

#define RAND (syRand() * (1.0f / 32768.0f))
#define DEG_ANG(d) ((s32) ((d) * 65536.0 / 360.0))

extern ParticleEmitterList *gParticleEmitterList;
extern ParticleWindList *gParticleWindList;
extern u8 *gParticleHeap[2];
extern NJS_MATRIX gFieldInvViewMatrix;
extern f32 gParticlePoint[4];
extern f32 gParticleDirection[4];
extern void AnglesToVec(void *, s32, s32);
extern NJS_TEXTURE_VTX *gFieldWorkBuffer;

void ParticleEmitterUpdate(ParticleEmitter *emitter);
void ParticleWindBlow(ParticleWind *wind, ParticleEmitter *emitter);
void ParticleWindUpdate(s32 index, ParticleWind *wind);

#define VEC_SUFFIX Particle
#include "field_vec_funcs.h"

/* makes room for a map's emitters */
void ParticleEmitterAlloc(s32 count) {
    ParticleEmitter *items;

    gParticleEmitterList->count = count;
    if (count != 0) {
        items = FldMemAlloc(count * sizeof(ParticleEmitter));
        if (items != NULL) {
            gParticleEmitterList->items = items;
            return;
        }
        /* and not 0 (looks unintended) */
        gParticleEmitterList->count = count;
        gParticleEmitterList->items = NULL;
    }
}

/* and for its winds */
void ParticleWindAlloc(s32 count) {
    ParticleWind *items;

    gParticleWindList->count = count;
    if (count != 0) {
        items = FldMemAlloc(count * sizeof(ParticleWind));
        if (items != NULL) {
            gParticleWindList->items = items;
            return;
        }
        gParticleWindList->count = count;
        gParticleWindList->items = NULL;
    }
}

/* the memory for an emitter's particles */
Particle *ParticleEmitterPiecesAlloc(s32 count) {
    return FldMemAlloc(count * sizeof(Particle));
}

/* empties both tables and gives back their memory */
void ParticleReset(void) {
    gParticleEmitterList->count = 0;
    gParticleHeap[1] = gParticleHeap[0];
    gParticleWindList->count = 0;
}

void ParticleEmitterSetCount(s32 count) {
    gParticleEmitterList->count = count;
}

void ParticleWindSetCount(s32 count) {
    gParticleWindList->count = count;
}

ParticleEmitter *ParticleEmitterGet(s32 index) {
    if (index < 0 || index >= gParticleEmitterList->count) {
        return NULL;
    }
    return &gParticleEmitterList->items[index];
}

ParticleEmitter *ParticleEmitterFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleEmitterList->count; i++) {
        if (gParticleEmitterList->items[i].id == id) {
            return &gParticleEmitterList->items[i];
        }
    }
    return NULL;
}

ParticleWind *ParticleWindGet(s32 index) {
    if (index < 0 || index >= gParticleWindList->count) {
        return NULL;
    }
    return &gParticleWindList->items[index];
}

ParticleWind *ParticleWindFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleWindList->count; i++) {
        if (gParticleWindList->items[i].id == id) {
            return &gParticleWindList->items[i];
        }
    }
    return NULL;
}

/* empty, and nothing calls it */
void ParticleStub(void) {
}

/* moves the particles on by a frame: the emitters, then the winds */
void ParticleUpdateAll(void) {
    s32 count;
    s32 i;

    count = gParticleEmitterList->count;
    for (i = 0; i < count; i++) {
        njPushMatrixEx();
        ParticleEmitterUpdate(&gParticleEmitterList->items[i]);
        njPopMatrixEx();
    }
    count = gParticleWindList->count;
    for (i = 0; i < count; i++) {
        ParticleWindUpdate(i, &gParticleWindList->items[i]);
    }
}

/* runs an emitter for some frames, for one that is to have been on already */
void ParticleEmitterPrewarm(s32 index, s32 frames) {
    ParticleEmitter *emitter = ParticleEmitterGet(index);
    ParticleWind *wind;
    s32 count;
    s16 *id;
    s16 number;
    s32 i;
    s32 j;

    if (emitter != NULL) {
        for (i = 0; i < frames; i++) {
            ParticleEmitterUpdate(emitter);
            count = gParticleWindList->count;
            id = emitter->winds;
            for (j = 0; j < count; j++) {
                number = *id++;
                if (number != -1) {
                    wind = ParticleWindGet(number);
                    if (wind != NULL) {
                        ParticleWindBlow(wind, emitter);
                    }
                }
            }
        }
    }
}

/* moves an emitter's particles on by a frame and starts new ones */
void ParticleEmitterUpdate(ParticleEmitter *emitter) {
    Particle *particles;
    Particle *p;
    PartTex *parent;
    NJS_VECTOR *dir;
    f32 *v;
    f32 count, value, spread, x, z, speed, size, range, turn;
    s32 flags;
    s32 pitch, yaw;
    s32 i;

    if (emitter->flags & EMITTER_PAUSED) {
        return;
    }
    particles = emitter->particles;
    parent = emitter->parent;
    if (parent != NULL) {
        MtxLoad(gFieldInvViewMatrix);
        njMultiMatrix(0, parent->matrix);
        v = gParticlePoint;
        *v++ = emitter->pos.x;
        *v++ = emitter->pos.y;
        *v++ = emitter->pos.z;
        *v = 1.0f;
        v = gParticlePoint;
        MtxTransformFull(v, v);
    } else {
        v = gParticlePoint;
        *v++ = emitter->pos.x;
        *v++ = emitter->pos.y;
        *v = emitter->pos.z;
    }
    v = gParticlePoint;
    emitter->worldPos.x = *v++;
    emitter->worldPos.y = *v++;
    emitter->worldPos.z = *v;
    for (i = 0; i < emitter->count; i++) {
        p = &particles[i];
        flags = p->flags;
        if (flags & PARTICLE_ALIVE) {
            p->pos.x += p->speed.x;
            p->pos.y += p->speed.y;
            p->pos.z += p->speed.z;
            p->life -= 1.0f;
            if (++p->frameTimer >= emitter->frameTime) {
                p->frameTimer = 0;
                p->frame++;
            }
            if (p->frame >= emitter->frames) {
                p->frame = 0;
            }
            if (p->life <= 0.0f) {
                p->flags = flags & ~PARTICLE_ALIVE;
            }
        }
    }
    if (!(emitter->flags & EMITTER_ON)) {
        return;
    }
    if (emitter->time >= emitter->emitTime + emitter->restTime) {
        emitter->time = 0;
        if (!(emitter->flags & EMITTER_LOOP)) {
            emitter->flags &= ~EMITTER_ON;
            return;
        }
    }
    if (emitter->time >= emitter->emitTime) {
        emitter->time++;
        return;
    }
    emitter->pending += emitter->rate;
    if (emitter->pending < 1.0f) {
        emitter->time++;
        return;
    }
    count = floorf(emitter->pending);
    emitter->pending -= count;
    for (i = 0; i < emitter->count; i++) {
        p = &particles[i];
        if (!(p->flags & PARTICLE_ALIVE)) {
            p->frame = 0;
            p->flags |= PARTICLE_ALIVE;
            p->frameTimer = 0;
            spread = RAND;
            spread *= emitter->radius;
            value = RAND * 2.0f * 3.1415f;
            x = spread * sinf(value);
            z = spread * cosf(value);
            value = emitter->life;
            range = emitter->lifeRange;
            value = value + RAND * range - range * 0.5f;
            p->life = value;
            v = gParticlePoint;
            *v++ = emitter->pos.x;
            *v++ = emitter->pos.y;
            *v++ = emitter->pos.z;
            *v = 1.0f;
            v = gParticlePoint;
            *v += x;
            v += 2;
            *v += z;
            if (emitter->parent != NULL) {
                MtxTransformFull(gParticlePoint, gParticlePoint);
            }
            v = gParticlePoint;
            p->pos.x = *v++;
            p->pos.y = *v++;
            p->pos.z = *v;
            dir = &p->speed;
            speed = emitter->speed;
            range = emitter->speedRange;
            speed = speed + RAND * 2.0f * range - range;
            pitch = emitter->pitch;
            turn = emitter->pitchRange;
            pitch = pitch + RAND * 2.0f * turn - turn;
            yaw = emitter->yaw;
            turn = emitter->yawRange;
            yaw = yaw + RAND * 2.0f * turn - turn;
            if (emitter->parent != NULL) {
                AnglesToVec(gParticleDirection, pitch, yaw);
                gParticleDirection[3] = 0.0f;
                MtxTransformFull(gParticleDirection, gParticleDirection);
                p->speed.x = gParticleDirection[0] * -speed;
                p->speed.y = gParticleDirection[1] * -speed;
                p->speed.z = gParticleDirection[2] * -speed;
            } else {
                AnglesToVec(&dir->x, pitch, yaw);
                p->speed.x *= -speed;
                p->speed.y *= -speed;
                p->speed.z *= -speed;
            }
            size = emitter->size;
            range = emitter->sizeRange;
            size = size + RAND * 2.0f * range - range;
            p->size = size;
            count -= 1.0f;
            if (count == 0.0f) {
                break;
            }
        }
    }
    emitter->time++;
}

/* radians per frame of a swing with this period */
static inline f32 AngularSpeed(f32 period) {
    if (period == 0.0f) {
        return 0.0f;
    }
    return 6.283f / period;
}

/* blows an emitter's particles with a wind that swings in strength and direction */
void ParticleWindBlow(ParticleWind *wind, ParticleEmitter *emitter) {
    NJS_VECTOR dir;
    f32 base, swing;
    s32 count;
    Particle *particles;
    f32 power;
    s32 pitch;
    s32 yaw;
    s32 time;
    s32 i;
    Particle *p;

    if (emitter->flags & EMITTER_PAUSED) {
        return;
    }
    time = wind->time;
    base = wind->power;
    swing = wind->powerSwing;
    power = base + swing * cosf(AngularSpeed(wind->powerPeriod) * time);
    base = wind->pitch;
    swing = wind->pitchSwing;
    pitch = DEG_ANG(base) + DEG_ANG(swing) * cosf(AngularSpeed(wind->pitchPeriod) * time);
    base = wind->yaw;
    swing = wind->yawSwing;
    yaw = DEG_ANG(base) + DEG_ANG(swing) * cosf(AngularSpeed(wind->yawPeriod) * time);
    AnglesToVec(&dir, pitch, yaw);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    count = emitter->count;
    particles = emitter->particles;
    for (i = 0; i < count; i++) {
        p = &particles[i];
        if (p->flags & PARTICLE_ALIVE) {
            if (wind->kind == 0) {
                p->pos.x += power * dir.x;
                p->pos.y += power * dir.y;
                p->pos.z += power * dir.z;
            } else {
                p->speed.x += power * dir.x;
                p->speed.y += power * dir.y;
                p->speed.z += power * dir.z;
            }
        }
    }
}

/* lets a wind blow on the emitters that name it */
void ParticleWindUpdate(s32 index, ParticleWind *wind) {
    ParticleEmitter *emitter;
    s32 count;
    s32 i;
    s32 j;
    s32 found;
    s16 *id;

    if (wind->flags & WIND_ON) {
        count = gParticleEmitterList->count;
        for (i = 0; i < count; i++) {
            found = 0;
            emitter = &gParticleEmitterList->items[i];
            id = emitter->winds;
            for (j = 0; j < EMITTER_WINDS; j++) {
                if (*id++ == index) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                ParticleWindBlow(wind, emitter);
            }
        }
        wind->time++;
    }
}

/* draws every emitter's particles as sprites, and shadows on the ground below them */
void ParticleDrawQuads(void) {
    FieldVec4 pos;
    NJS_QUAD_TEXTURE quad;
    ParticleEmitter *emitter;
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
    distance = gFieldDisplay.screen.dist;
    cx = gFieldDisplay.screen.cx;
    zoom = camField.zoom;
    cy = gFieldDisplay.screen.cy;
    quad.u1 = 0.0f;
    quad.v1 = 0.0f;
    quad.u2 = 1.0f;
    quad.v2 = 1.0f;
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    njTextureClamp(1);
    njTextureClamp(2);
    for (i = 0; i < count; i++) {
        emitter = &gParticleEmitterList->items[i];
        if (!(emitter->flags & EMITTER_SHOWN)) {
            continue;
        }
        if (emitter->flags & EMITTER_ADDITIVE) {
            njColorBlendingMode(1, 10);
        } else {
            njColorBlendingMode(1, 6);
        }
        alive = 0;
        for (j = 0; j < emitter->count; j++) {
            p = &emitter->particles[j];
            if (p->flags & PARTICLE_ALIVE) {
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
            if (p->flags & PARTICLE_ALIVE) {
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
        if (emitter->flags & EMITTER_SHADOWS) {
            njColorBlendingMode(1, 6);
            (*(s32(**)(s32)) njSetTextureNumGSlot)(0x31020);
            (*(void (**)(s32)) njDrawTexture3DExStartSlot)(1);
            for (j = 0; j < emitter->count; j++) {
                p = &emitter->particles[j];
                if (p->flags & PARTICLE_ALIVE) {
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
                    y = emitter->worldPos.y + emitter->shadowY;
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
    njTextureClamp(0);
}
