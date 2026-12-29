#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec0011A558;

typedef struct {
    f32 x, y, z;
    s32 value;
} Point0011A558;

typedef struct {
    s32 id;                     /* +0x0 */
    u8 pad4[0x2C];
    s16 *events;                /* +0x30 */
    s16 *loop;                  /* +0x34 */
    f32 frame;                  /* +0x38 */
    u8 pad3C[4];
    f32 loop_frame;             /* +0x40 */
    f32 end_frame;              /* +0x44 */
    s32 action;                 /* +0x48 */
    u8 pad4C[0x14];
    u32 flags;                  /* +0x60 */
    u8 pad64[0x10];
    s32 skill;                  /* +0x74 */
    s32 move;                   /* +0x78 */
    u8 pad7C[4];
    Vec0011A558 position;       /* +0x80 */
    u8 pad8C[0x94];
    u8 *stats;                  /* +0x120 */
    u8 pad124[0x3C];
    s32 weapon;                 /* +0x160 */
} Unit0011A558;

typedef struct {
    s32 keys[5];
    s32 values[1];
} Map0011A558;

extern Map0011A558 btlMotionEvents;
extern s32 btlPhase;
extern s32 btlActingUnit;
extern u8 *gItems;
extern u8 *gPartyMoves;
extern s32 gSpecialBattle;

extern void SePlay(s32, Vec0011A558 *);
extern void BtlUnitPartDispSet(Unit0011A558 *, s32, s32);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void FxTraceStart(Unit0011A558 *, s32, Point0011A558 *, s32, s32);
extern void FxTraceStopAll(s32);
extern void FxTraceSetColorKind(s32, s32, s32);
extern void FxTraceSetPoint(s32, Point0011A558 *);

/* Runs the events of a unit's motion up to its frame; the ones for the caller
   are listed at btlMotionEvents. Returns their number. */
s32 UnitMotionEventsRun(Unit0011A558 *unit, s32 n) {
    Point0011A558 point[2];
    s16 *cmd = unit->events;
    s16 *start = cmd;
    s32 code;

    while (n < 4) {
        if (unit->events != NULL && *cmd < 0) {
            unit->events = NULL;
        }
        if (unit->events == NULL) {
            break;
        }
        if (*cmd <= unit->frame) {
            cmd++;
            code = *cmd;
            if (code >= 0x400) {
                switch (code) {
                case 0x400:
                    BtlUnitPartDispSet(unit, cmd[3], cmd[2]);
                    break;
                case 0x401:
                    if (cmd[2] == 0) {
                        unit->loop_frame = cmd[-1];
                        unit->loop = start;
                    } else {
                        unit->end_frame = cmd[-1];
                    }
                    break;
                case 0x402:
                    PtclBtlDustSpawn(0x80, 0, unit->position.x, unit->position.z);
                    break;
                case 0x403:
                    if (cmd[2] == 1) {
                        unit->flags |= 2;
                    } else {
                        unit->flags &= ~2u;
                    }
                    break;
                case 0x404:
                    switch (cmd[2]) {
                    case 0:
                        FxTraceStopAll(unit->id);
                        break;
                    case 1:
                        point[0].value = cmd[4];
                        point[1].value = cmd[5];
                        if (btlActingUnit != 12 || btlPhase != 0x80 || gSpecialBattle >= 0x65) {
                            point[0].x = point[0].y = point[0].z = point[1].x = point[1].y = point[1].z = 0.0f;
                            FxTraceStart(unit, cmd[3], point, 8, 8);
                        } else {
                            FxTraceStart(unit, cmd[3], point, 8, 1);
                        }
                        if (unit->id < 4) {
                            if ((u32) (unit->action - 0x85) < 2) {
                                if (unit->weapon > 0) {
                                    s8 *item = (s8 *) gItems + *(s32 *) (gItems + unit->weapon * 0x50 + 0x44);

                                    if (item[0xB]) {
                                        FxTraceSetColorKind(unit->id, cmd[3], 1);
                                    } else if (item[0xC]) {
                                        FxTraceSetColorKind(unit->id, cmd[3], 2);
                                    } else if (item[0xD]) {
                                        FxTraceSetColorKind(unit->id, cmd[3], 3);
                                    } else if (item[0xE]) {
                                        FxTraceSetColorKind(unit->id, cmd[3], 4);
                                    } else if (item[0xF]) {
                                        FxTraceSetColorKind(unit->id, cmd[3], 5);
                                    }
                                }
                            } else if (unit->action == 0xA2) {
                                s8 *move = (s8 *) gPartyMoves + unit->move * 0x6C;

                                if (move[0x2F] > 0) {
                                    FxTraceSetColorKind(unit->id, cmd[3], move[0x2E] + 1);
                                }
                            }
                        } else if (unit->action == 0xA5) {
                            if (unit->skill < 5) {
                                s8 *skill = (s8 *) unit->stats + (unit->skill * 0x3C + 0xDC);

                                if (skill[0x33] > 0) {
                                    FxTraceSetColorKind(unit->id, cmd[3], skill[0x32] + 1);
                                }
                            }
                        }
                        break;
                    }
                    break;
                case 0x405:
                    point[0].value = cmd[2];
                    point[0].x = cmd[3] * 0.1f;
                    point[0].y = cmd[5] * 0.1f;
                    point[0].z = cmd[4] * -0.1f;
                    FxTraceSetPoint(unit->id, point);
                    break;
                case 0x406:
                    FxTraceSetColorKind(unit->id, cmd[2], cmd[3]);
                    break;
                case 0x7FFF:
                    SePlay(cmd[2], &unit->position);
                    break;
                }
                cmd++;
            } else {
                cmd++;
                btlMotionEvents.values[n] = (s32) cmd;
                btlMotionEvents.keys[n] = code;
                n++;
            }
            cmd += *cmd + 1;
            unit->events = cmd;
        } else {
            break;
        }
    }
    btlMotionEvents.keys[n] = 0;
    return n;
}
