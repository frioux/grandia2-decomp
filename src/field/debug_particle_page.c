/*
 * The debug particle page.
 */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[2];
    s16 id;
    u16 flags;
    u8 pad6[6];
    f32 position[3];
    f32 speed[3];
    u8 pad24[8];
    f32 origin[3];
    u8 pad38[0xC];
    s32 angle44;
    u8 pad48[4];
    s32 angle4C;
} Emitter;

typedef struct {
    u8 pad0[2];
    s16 id;
    u16 flags;
    u8 pad6[6];
    f32 position[3];
    f32 speed[3];
    f32 angle24;
} Particle;

extern char *gDebugParticleSwitchNames[]; /* off, on */
extern s32 gDebugParticleCursor;     /* row */
extern s32 gDebugParticleCursorLine;     /* cursor line */
extern s32 gDebugParticleEmitterIndex;     /* emitter shown */
extern s32 gDebugParticleIndex;     /* particle shown */

extern Emitter *ParticleEmitterGet(s32);
extern Particle *ParticleWindGet(s32);

/* "PARTICLE": shows an emitter and a particle, and switches them on and off */
void DebugParticlePage(void) {
    Emitter *emitter;
    Particle *particle;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugParticleCursor -= 1;
            if (gDebugParticleCursor < 0) {
                gDebugParticleCursor = 3;
            }
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugParticleCursor += 1;
            if (gDebugParticleCursor >= 4) {
                gDebugParticleCursor = 0;
            }
        }
        switch (gDebugParticleCursor) {
        case 0:
            gDebugParticleCursorLine = 0;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugParticleEmitterIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugParticleEmitterIndex += 1;
            }
            if (gDebugParticleEmitterIndex < 0) {
                gDebugParticleEmitterIndex = 0;
            }
            break;
        case 1:
            gDebugParticleCursorLine = gDebugParticleCursor;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                emitter = ParticleEmitterGet(gDebugParticleEmitterIndex);
                if (emitter != 0) {
                    emitter->flags ^= 1;
                }
            }
            break;
        case 2:
            gDebugParticleCursorLine = 6;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugParticleIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugParticleIndex += 1;
            }
            if (gDebugParticleIndex < 0) {
                gDebugParticleIndex = 0;
            }
            break;
        case 3:
            gDebugParticleCursorLine = 7;
            if (gDebugParticleIndex < 0) {
                gDebugParticleIndex = 0;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                particle = ParticleWindGet(gDebugParticleIndex);
                if (particle != 0) {
                    particle->flags ^= 1;
                }
            }
            break;
        }
    }
    njPrintC((gDebugParticleCursorLine + 5) | 0x10000, STR_0023FA38);
    emitter = ParticleEmitterGet(gDebugParticleEmitterIndex);
    if (emitter != 0) {
        njPrint(0x20005, STR_0023FA40, gDebugParticleEmitterIndex);
        njPrint(0xC0005, STR_0023FA48, emitter->id);
        njPrint(0x20006, STR_0023FA58, gDebugParticleSwitchNames[emitter->flags & 1]);
        njPrint(0xC0006, STR_0023FA68, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 1)]);
        njPrint(0x160006, STR_0023FA78, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 2)]);
        njPrint(0x200006, STR_0023FA88, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 3)]);
        njPrint(0x20007, STR_0023FA98, (s16)emitter->flags);
        njPrint(0x20008, STR_0023FAA8, emitter->origin[0], emitter->origin[1], emitter->origin[2]);
        njPrint(0x20009, STR_0023FAC8, emitter->angle44, emitter->angle4C);
    }
    particle = ParticleWindGet(gDebugParticleIndex);
    if (particle != 0) {
        njPrint(0x2000B, STR_0023FA40, gDebugParticleIndex);
        njPrint(0xC000B, STR_0023FA48, particle->id);
        njPrint(0x2000C, STR_0023FA58, gDebugParticleSwitchNames[particle->flags & 1]);
        njPrint(0xC000C, STR_0023FA68, gDebugParticleSwitchNames[DebugFlagBit(particle->flags, 1)]);
        njPrint(0x16000C, STR_0023FA78, gDebugParticleSwitchNames[DebugFlagBit(particle->flags, 2)]);
        njPrint(0x20000C, STR_0023FA88, gDebugParticleSwitchNames[DebugFlagBit(particle->flags, 3)]);
        njPrint(0x2000D, STR_0023FA98, (s16)particle->flags);
        njPrint(0x2000E, STR_0023FAE0, particle->position[0], particle->position[1], particle->position[2]);
        njPrint(0x2000F, STR_0023FAC8, particle->speed[0], particle->angle24);
    }
}
