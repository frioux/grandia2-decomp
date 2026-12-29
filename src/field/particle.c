/*
 * Particle emitters and their particles.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "ninja.h"

#define RAND (syRand() * (1.0f / 32768.0f))
#define DEG_ANG(d) ((s32) ((d) * 65536.0 / 360.0))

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
    u16 pad0;
    s16 id;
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s16 id;
    s16 pad2;
    s16 unk4;
    s16 kind;
    s32 time;
    f32 power;
    f32 powerSwing;
    f32 powerPeriod;
    f32 pitch;
    f32 pitchSwing;
    f32 pitchPeriod;
    f32 yaw;
    f32 yawSwing;
    f32 yawPeriod;
} Wind;

typedef struct {
    u8 flags;
    u8 pad1[3];
    Vec pos;
    Vec speed;
    u8 pad1C[8];
} Particle2;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[6];
    s16 count;
    u8 padE[0xAE];
    Particle2 *particles;
} Emitter2;

typedef struct  {
    u8 pad0[0x12];
    s16 ids[3];
    u8 pad18[0xA8];
} S229428Entry;

typedef struct  {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s32 count;
} S229428;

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
} Particle3;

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
    Particle3 *particles;
} Emitter3;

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

typedef struct {
    s32 count;
    Emitter *entries;
} ParticleEmitterList;

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0x2C];
} WindSlot;

/* what pushes the particles about */
typedef struct {
    s32 count;
    WindSlot *entries;
} WindList;

s32 FogIsOn(void);
extern s32 FldMemAlloc(s32);
extern ParticleEmitterList *gParticleEmitterList;
extern WindList *gParticleList;
extern u8 *gParticleHeap[2];
extern NJS_MATRIX gFieldInvViewMatrix;
extern f32 gParticlePoint[4];
extern f32 gParticleDirection[4];
extern s32 MtxLoad(NJS_MATRIX *);
extern void AnglesToVec(void *, s32, s32);
extern View gFieldDisplay;
extern f32 gCamZoom;
extern NJS_TEXTURE_VTX *gFieldWorkBuffer;

void ParticleEmitterUpdate(Emitter *emitter);
void ParticleUpdateFromEmitter(Wind *wind, Emitter2 *emitter);
void ParticleUpdate(s32 id, S229428 *obj);

s32 ParticleTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirParticle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirParticle(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirParticle(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirParticle(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWParticle(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleParticle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulParticle(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Particle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyParticle(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterParticle(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeParticle(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossParticle(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotParticle(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisParticle(f32 *in, f32 *out) {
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

void ParticleEmitterAlloc(s32 count) {
    Emitter *entries;

    gParticleEmitterList->count = count;
    if (count != 0) {
        entries = (Emitter *) FldMemAlloc(count * 0xC0);
        if (entries != NULL) {
            gParticleEmitterList->entries = entries;
            return;
        }
        gParticleEmitterList->count = count;
        gParticleEmitterList->entries = NULL;
    }
}

void ParticleAlloc(s32 count) {
    WindSlot *entries;

    gParticleList->count = count;
    if (count != 0) {
        entries = (WindSlot *) FldMemAlloc(count * 0x30);
        if (entries != NULL) {
            gParticleList->entries = entries;
            return;
        }
        gParticleList->count = count;
        gParticleList->entries = NULL;
    }
}

s32 ParticleEmitterPiecesAlloc(s32 arg0) {
    return FldMemAlloc(arg0 * 0x24);
}

/* empties both tables and gives back their memory */
void ParticleReset(void) {
    gParticleEmitterList->count = 0;
    gParticleHeap[1] = gParticleHeap[0];
    gParticleList->count = 0;
}

void ParticleEmitterSetCount(s32 arg0) {
    gParticleEmitterList->count = arg0;
}

void ParticleSetCount(s32 arg0) {
    gParticleList->count = arg0;
}

s32 ParticleEmitterGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(gParticleEmitterList) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(gParticleEmitterList) + 4) + (arg0 * 0xC0);
}

/* the entry at an index, and the one with an id */
Emitter *ParticleEmitterFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleEmitterList->count; i++) {
        if (gParticleEmitterList->entries[i].id == id) {
            return &gParticleEmitterList->entries[i];
        }
    }
    return NULL;
}

s32 ParticleGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(gParticleList) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(gParticleList) + 4) + (arg0 * 0x30);
}

/* the entry at an index, and the one with an id */
WindSlot *ParticleFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleList->count; i++) {
        if (gParticleList->entries[i].id == id) {
            return &gParticleList->entries[i];
        }
    }
    return NULL;
}

void func_002288A0(void) {
}

void ParticleDrawAll(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    temp_s1_2 = *((s32 *) (((u8 *) gParticleEmitterList) + 0));
    var_s0 = 0;
    if (temp_s1_2 > 0) {
        do {
            (*((s32 (**)()) njPushMatrixExSlot))();
            temp_a0 = var_s0 * 0xC0;
            var_s0 += 1;
            ParticleEmitterUpdate((*((s32 *) (((u8 *) gParticleEmitterList) + 4))) + temp_a0);
            (*((s32 (**)()) njPopMatrixExSlot))();
        }
        while (var_s0 < temp_s1_2);
    }
    temp_s1_2 = *((s32 *) (((u8 *) gParticleList) + 0));
    var_s0_2 = 0;
    if (temp_s1_2 > 0) {
        var_s2 = 0;
        do {
            temp_a0_2 = var_s0_2;
            var_s0_2 += 1;
            ParticleUpdate(temp_a0_2, (*((s32 *) (((u8 *) gParticleList) + 4))) + var_s2);
            var_s2 += 0x30;
        }
        while (var_s0_2 < temp_s1_2);
    }
}

void ParticleEmitterPrewarm(s32 arg0, s32 arg1) {
    s16 *var_s2;
    s16 temp_a0;
    int new_var2; /* matching quirk */
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    int new_var3; /* matching quirk */
    s32 var_s1;
    temp_v0 = ParticleEmitterGet(arg0);
    if ((temp_v0 != 0)) {
        var_s0 = 0;
        new_var2 = 0;
        if (arg1 > new_var2) {
            do {
                ParticleEmitterUpdate(temp_v0);
                temp_s4 = gParticleList->count;
                var_s2 = temp_v0 + 0x12;
                var_s1 = new_var2;
                new_var3 = 0;
                if (temp_s4 > new_var3) {
                    do {
                        temp_a0 = *var_s2;
                        var_s2 += 1;
                        if (temp_a0 != (-1)) {
                            temp_v0_2 = ParticleGet(temp_a0);
                            if (temp_v0_2 != 0) {
                                ParticleUpdateFromEmitter(temp_v0_2, temp_v0);
                            }
                        }
                        var_s1 += 1;
                    }
                    while (var_s1 < temp_s4);
                    var_s0 += 1;
                } else {
                    var_s0 += 1;
                }
            }
            while (var_s0 < arg1);
        }
    }
}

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

/* radians per frame of a swing with this period */
static inline f32 AngularSpeed(f32 period) {
    if (period == 0.0f) {
        return 0.0f;
    }
    return 6.283f / period;
}

/* blows an emitter's particles with a wind that swings in strength and direction */
void ParticleUpdateFromEmitter(Wind *wind, Emitter2 *emitter) {
    Vec dir;
    f32 base, swing;
    s32 count;
    Particle2 *particles;
    f32 power;
    s32 pitch;
    s32 yaw;
    s32 time;
    s32 i;
    Particle2 *p;

    if (emitter->flags & 0x20) {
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
        if (p->flags & 1) {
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

void ParticleUpdate(s32 id, S229428 *obj) {
    S229428Entry *e;
    s32 n;
    s32 i;
    s32 j;
    s32 found;
    s16 *ids;
    if (obj->flags & 1) {
        n = gParticleEmitterList->count;
        for (i = 0; i < n; i++) {
            found = 0;
            e = &gParticleEmitterList->entries[i];
            ids = e->ids;
            for (j = 0; j < 3; j++) {
                if ((*(ids++)) == id) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                ParticleUpdateFromEmitter(obj, e);
            }
        }
        obj->count++;
    }
}

/* draws every emitter's particles as sprites, and shadows on the ground below them */
void ParticleDrawQuads(void) {
    Vec4 pos;
    NJS_QUAD_TEXTURE quad;
    Emitter3 *emitter;
    Particle3 *p;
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
