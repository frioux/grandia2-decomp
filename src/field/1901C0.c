#include "common.h"
#include "field_debug.h"
#include "field_particle.h"

extern char *gDebugParticleSwitchNames[]; /* off, on */
extern s32 gDebugParticleCursor;     /* row */
extern s32 gDebugParticleCursorLine;     /* cursor line */
extern s32 gDebugParticleEmitterIndex;     /* emitter shown */
extern s32 gDebugParticleIndex;     /* wind shown */

/* "PARTICLE": shows an emitter and a wind, and switches them on and off */
void DebugParticlePage(void) {
    ParticleEmitter *emitter;
    ParticleWind *wind;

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
                    emitter->flags ^= EMITTER_ON;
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
                wind = ParticleWindGet(gDebugParticleIndex);
                if (wind != 0) {
                    wind->flags ^= WIND_ON;
                }
            }
            break;
        }
    }
    njPrintC((gDebugParticleCursorLine + 5) | 0x10000, STR_0023FA38);
    emitter = ParticleEmitterGet(gDebugParticleEmitterIndex);
    if (emitter != NULL) {
        njPrint(0x20005, STR_0023FA40, gDebugParticleEmitterIndex);
        njPrint(0xC0005, STR_0023FA48, emitter->id);
        njPrint(0x20006, STR_0023FA58, gDebugParticleSwitchNames[emitter->flags & 1]);
        njPrint(0xC0006, STR_0023FA68, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 1)]);
        njPrint(0x160006, STR_0023FA78, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 2)]);
        njPrint(0x200006, STR_0023FA88, gDebugParticleSwitchNames[DebugFlagBit(emitter->flags, 3)]);
        njPrint(0x20007, STR_0023FA98, (s16)emitter->flags);
        njPrint(0x20008, STR_0023FAA8, emitter->pos.x, emitter->pos.y, emitter->pos.z);
        njPrint(0x20009, STR_0023FAC8, emitter->pitch, emitter->yaw);
    }
    wind = ParticleWindGet(gDebugParticleIndex);
    if (wind != NULL) {
        njPrint(0x2000B, STR_0023FA40, gDebugParticleIndex);
        njPrint(0xC000B, STR_0023FA48, wind->id);
        njPrint(0x2000C, STR_0023FA58, gDebugParticleSwitchNames[wind->flags & 1]);
        njPrint(0xC000C, STR_0023FA68, gDebugParticleSwitchNames[DebugFlagBit(wind->flags, 1)]);
        njPrint(0x16000C, STR_0023FA78, gDebugParticleSwitchNames[DebugFlagBit(wind->flags, 2)]);
        njPrint(0x20000C, STR_0023FA88, gDebugParticleSwitchNames[DebugFlagBit(wind->flags, 3)]);
        njPrint(0x2000D, STR_0023FA98, (s16)wind->flags);
        njPrint(0x2000E, STR_0023FAE0, wind->power, wind->powerSwing, wind->powerPeriod);
        njPrint(0x2000F, STR_0023FAC8, wind->pitch, wind->yaw);
    }
}
