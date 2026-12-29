#include "common.h"
#include "slots.h"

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
} Particle;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[6];
    s16 count;
    u8 padE[0xAE];
    Particle *particles;
} Emitter;

extern void AnglesToVec(Vec *, s32, s32);

#define DEG_ANG(d) ((s32) ((d) * 65536.0 / 360.0))

/* radians per frame of a swing with this period */
static inline f32 AngularSpeed(f32 period) {
    if (period == 0.0f) {
        return 0.0f;
    }
    return 6.283f / period;
}
/* blows an emitter's particles with a wind that swings in strength and direction */
void ParticleUpdateFromEmitter(Wind *wind, Emitter *emitter) {
    Vec dir;
    f32 base, swing;
    s32 count;
    Particle *particles;
    f32 power;
    s32 pitch;
    s32 yaw;
    s32 time;
    s32 i;
    Particle *p;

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
