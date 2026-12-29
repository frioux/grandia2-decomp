#include "common.h"
#include "ninja.h"
#include "slots.h"

typedef struct {
    u8 flags;
    s8 frameTimer;
    s8 frame;
    u8 pad3;
    NJS_VECTOR pos;
    NJS_VECTOR speed;
    f32 size;
    f32 life;
} Particle;

typedef struct {
    u8 pad0[0xC];
    NJS_MATRIX matrix;
} EmitterParent;

typedef struct {
    u8 pad0[4];
    u16 flags;
    s16 time;
    s16 emitTime;
    s16 restTime;
    s16 count;
    s16 growTime;
    s16 fadeTime;
    u8 pad12[6];
    s16 life;
    s16 lifeRange;
    s16 size;
    s16 sizeRange;
    f32 pending;
    f32 speed;
    f32 speedRange;
    NJS_VECTOR pos;
    NJS_VECTOR worldPos;
    s32 pitch;
    s32 pitchRange;
    s32 yaw;
    s32 yawRange;
    f32 radius;
    f32 rate;
    u8 pad5C[0x10];
    EmitterParent *parent;
    s32 texture;
    s16 frames;
    s16 frameTime;
    u8 pad78[0x44];
    Particle *particles;
} Emitter;

extern NJS_MATRIX gFieldInvViewMatrix;
extern f32 gParticlePoint[4];
extern f32 gParticleDirection[4];
extern s32 MtxLoad(NJS_MATRIX *);
extern void MtxTransformFull(f32 *, f32 *);
extern void AnglesToVec(f32 *, s32, s32);

#define RAND (syRand() * (1.0f / 32768.0f))

/* moves an emitter's particles on by a frame and starts new ones */
void ParticleEmitterUpdate(Emitter *emitter) {
    Particle *particles;
    Particle *p;
    EmitterParent *parent;
    NJS_VECTOR *dir;
    f32 *v;
    f32 count, value, spread, x, z, speed, size, range, turn;
    s32 flags;
    s32 pitch, yaw;
    s32 i;

    if (emitter->flags & 0x20) {
        return;
    }
    particles = emitter->particles;
    parent = emitter->parent;
    if (parent != NULL) {
        MtxLoad(&gFieldInvViewMatrix);
        (*(void (**)(NJS_MATRIX *, NJS_MATRIX *)) njMultiMatrixSlot)(NULL, &parent->matrix);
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
        if (flags & 1) {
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
                p->flags = flags & ~1;
            }
        }
    }
    if (!(emitter->flags & 1)) {
        return;
    }
    if (emitter->time >= emitter->emitTime + emitter->restTime) {
        emitter->time = 0;
        if (!(emitter->flags & 2)) {
            emitter->flags &= ~1;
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
        if (!(p->flags & 1)) {
            p->frame = 0;
            p->flags |= 1;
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
