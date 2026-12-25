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

extern char *D_00236C90[]; /* off, on */
extern s32 D_00236C98;     /* row */
extern s32 D_00236C9C;     /* cursor line */
extern s32 D_00236CA0;     /* emitter shown */
extern s32 D_00236CA4;     /* particle shown */
extern Emitter *func_002287B0(s32);
extern Particle *func_00228828(s32);

static __inline__ u64 FlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}

/* "PARTICLE": shows an emitter and a particle, and switches them on and off */
void func_001901C0(void) {
    Emitter *emitter;
    Particle *particle;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236C98 -= 1;
            if (D_00236C98 < 0) {
                D_00236C98 = 3;
            }
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236C98 += 1;
            if (D_00236C98 >= 4) {
                D_00236C98 = 0;
            }
        }
        switch (D_00236C98) {
        case 0:
            D_00236C9C = 0;
            if (gFieldPad->pressed & 0x40) {
                D_00236CA0 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236CA0 += 1;
            }
            if (D_00236CA0 < 0) {
                D_00236CA0 = 0;
            }
            break;
        case 1:
            D_00236C9C = D_00236C98;
            if (gFieldPad->pressed & 0xC0) {
                emitter = func_002287B0(D_00236CA0);
                if (emitter != 0) {
                    emitter->flags ^= 1;
                }
            }
            break;
        case 2:
            D_00236C9C = 6;
            if (gFieldPad->pressed & 0x40) {
                D_00236CA4 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236CA4 += 1;
            }
            if (D_00236CA4 < 0) {
                D_00236CA4 = 0;
            }
            break;
        case 3:
            D_00236C9C = 7;
            if (D_00236CA4 < 0) {
                D_00236CA4 = 0;
            }
            if (gFieldPad->pressed & 0xC0) {
                particle = func_00228828(D_00236CA4);
                if (particle != 0) {
                    particle->flags ^= 1;
                }
            }
            break;
        }
    }
    DebugPuts((D_00236C9C + 5) | 0x10000, STR_0023FA38);
    emitter = func_002287B0(D_00236CA0);
    if (emitter != 0) {
        DebugPrintf(0x20005, STR_0023FA40, D_00236CA0);
        DebugPrintf(0xC0005, STR_0023FA48, emitter->id);
        DebugPrintf(0x20006, STR_0023FA58, D_00236C90[emitter->flags & 1]);
        DebugPrintf(0xC0006, STR_0023FA68, D_00236C90[FlagBit(emitter->flags, 1)]);
        DebugPrintf(0x160006, STR_0023FA78, D_00236C90[FlagBit(emitter->flags, 2)]);
        DebugPrintf(0x200006, STR_0023FA88, D_00236C90[FlagBit(emitter->flags, 3)]);
        DebugPrintf(0x20007, STR_0023FA98, (s16)emitter->flags);
        DebugPrintf(0x20008, STR_0023FAA8, emitter->origin[0], emitter->origin[1], emitter->origin[2]);
        DebugPrintf(0x20009, STR_0023FAC8, emitter->angle44, emitter->angle4C);
    }
    particle = func_00228828(D_00236CA4);
    if (particle != 0) {
        DebugPrintf(0x2000B, STR_0023FA40, D_00236CA4);
        DebugPrintf(0xC000B, STR_0023FA48, particle->id);
        DebugPrintf(0x2000C, STR_0023FA58, D_00236C90[particle->flags & 1]);
        DebugPrintf(0xC000C, STR_0023FA68, D_00236C90[FlagBit(particle->flags, 1)]);
        DebugPrintf(0x16000C, STR_0023FA78, D_00236C90[FlagBit(particle->flags, 2)]);
        DebugPrintf(0x20000C, STR_0023FA88, D_00236C90[FlagBit(particle->flags, 3)]);
        DebugPrintf(0x2000D, STR_0023FA98, (s16)particle->flags);
        DebugPrintf(0x2000E, STR_0023FAE0, particle->position[0], particle->position[1], particle->position[2]);
        DebugPrintf(0x2000F, STR_0023FAC8, particle->speed[0], particle->angle24);
    }
}
