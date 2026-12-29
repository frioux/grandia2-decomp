/* The commands a townsperson's script can run: showing and hiding it, turning, its icon, sounds and flags. */
#pragma oldas
#include "common.h"
#include "field_tenant.h"

void ChrTenantSlotsMoveAdd41(TenantChr *, s32, s32, f32, f32);
extern s8 gChrTenantIconShown;
extern f32 gChrTenantIcon[4];
extern void ChrTenantAiRestart(s32, s32);
extern s32 gChrTenantFidgetSign;
extern void FieldPolarOffset(f32 dist, f32 pitch, f32 yaw, f32 *out);
s32 ChrTenantMoveToward(TenantChr *, f32 *, s32, s32);
void OccsWakeById(s32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);
extern void EvtScnrFlagSet(s32, s32);

/* the tenant sees and hears again */
s32 ChrTenantOpSenseOn(void *ctl, TenantChr *c) {
    if (c->record != 0) {
        c->record->senses |= TENANT_SENSE_HEARING;
        c->record->senses |= TENANT_SENSE_SIGHT;
        return 0;
    }
}

/* it stops seeing */
s32 ChrTenantOpSightOff(void *ctl, TenantChr *c) {
    if (c->record != 0) {
        c->record->senses &= ~TENANT_SENSE_SIGHT;
        return 0;
    }
}

/* it sees again */
s32 ChrTenantOpSightOn(s32 arg0, TenantChr *c) {
    c->record->senses |= TENANT_SENSE_SIGHT;
    return 0;
}

/* fades the tenant in and wakes its senses */
s32 ChrTenantOpAppear(void *ctl, TenantChr *c) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == TENANT_OP_APPEAR) {
        c->flags |= TENANT_SOLID;
        c->state = 0;
        if (c->record != 0) {
            c->record->senses |= TENANT_SENSE_HEARING;
            c->record->senses |= TENANT_SENSE_SIGHT;
        }
        return 0;
    } else {
        c->wait = 0;
        c->state = TENANT_OP_APPEAR;
        ChrTenantSlotsMoveAdd41(c, 0xFFFFFF, 0x1E, 1.0f, 0.0f);
        c->flags |= TENANT_SHOWN;
    }
    return 1;
}

static inline s32 ClearBit(s32 flags, s32 bit) {
    return flags & ~bit;
}

/* fades it out and ends its senses */
s32 ChrTenantOpDisappear(void *ctl, TenantChr *c) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == TENANT_OP_DISAPPEAR) {
        c->flags = ClearBit(ClearBit((u16)c->flags, TENANT_SHOWN), TENANT_SOLID);
        c->state = 0;
        if (c->record != 0) {
            c->record->senses = ClearBit(c->record->senses, TENANT_SENSE_HEARING);
            c->record->senses = ClearBit(c->record->senses, TENANT_SENSE_SIGHT);
        }
        return 0;
    } else {
        c->state = TENANT_OP_DISAPPEAR;
        c->wait = 0x1E;
        ChrTenantSlotsMoveAdd41(c, 0xFFFFFF, 0x1E, 0.0f, 1.0f);
    }
    return 1;
}

/* puts other tenants on their script of having noticed the leader */
s32 ChrTenantOpRestartAi(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ChrTenantAiRestart(arg2, arg3);
    return 0;
}

/* an icon over its head for time frames */
s32 ChrTenantOpShowIcon(void *ctl, TenantChr *c, s32 radius, s32 time) {
    if (c->wait > 0) {
        c->wait--;
    } else if (c->state == TENANT_OP_ICON) {
        c->state = 0;
        gChrTenantIconShown = 0;
        return 0;
    } else {
        c->state = TENANT_OP_ICON;
        c->wait = time;
        gChrTenantIconShown = 1;
        gChrTenantIcon[0] = c->model->pos[0];
        gChrTenantIcon[1] = c->model->pos[1];
        gChrTenantIcon[2] = c->model->pos[2];
        gChrTenantIcon[3] = radius;
        c->speed = 0;
        c->vel[0] = 0;
        c->vel[1] = 0;
        c->vel[2] = 0;
    }
    return 1;
}

/* Three short movements of a character: a shake, a hop aside and a spin. */
s32 ChrTenantOpFidget(s32 unused, TenantChr *c, s32 mode, s32 n) {
    f32 at[3];
    f32 speed;
    s32 angle;
    s32 flip;

    /* matching quirk: the amounts are set before the switch */
    s32 on = 8;
    s32 height = 16;
    s32 frames = 16;
    s32 step = 6;

    at[0] = c->model->pos[0];
    at[1] = c->model->pos[1];
    at[2] = c->model->pos[2];
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
        return 0;
    case 3:
    case 4:
    case 5:
        if (c->state == TENANT_OP_FIDGET) {
            if ((s16) c->wait >= 4) {
                c->wait--;
                if (mode == 3) {
                    s32 d;

                    flip = c->wait & 4;
                    if (on == 0) {
                        flip = 0;
                    }
                    if (flip) {
                        gChrTenantFidgetSign = -1;
                    } else {
                        gChrTenantFidgetSign = 1;
                    }
                    d = gChrTenantFidgetSign;
                    at[0] += d;
                    at[1] = c->model->pos[1] + height * d;
                    at[2] += d;
                } else if (mode == 4) {
                    flip = c->wait & 2;
                    if (on == 0) {
                        flip = 0;
                    }
                    if (flip) {
                        gChrTenantFidgetSign = -1;
                    } else {
                        gChrTenantFidgetSign = 1;
                    }
                } else if (mode == 5) {
                    switch ((c->wait & 0x18) >> 3) {
                    case 0:
                        c->dir += 0x888;
                        break;
                    case 1:
                        c->dir -= 0x888;
                        break;
                    case 2:
                        c->dir -= 0x888;
                        break;
                    case 3:
                        c->dir += 0x888;
                        break;
                    }
                    c->dir = (u16) c->dir;
                }
                if (mode == 4) {
                    speed = 4.0f;
                    angle = 180 - (s32) (c->model->ang[1] * 360.0 / 65536.0);
                    angle += gChrTenantFidgetSign * 90;
                    if (angle < -360) {
                        angle += 360;
                    }
                    if (angle > 360) {
                        angle -= 360;
                    }
                    FieldPolarOffset(speed, 90.0f, angle, at);
                    at[0] = c->model->pos[0] + at[0] * speed;
                    at[1] = c->model->pos[1];
                    at[2] = c->model->pos[2] + at[2] * speed;
                }
            } else {
                c->state = 0;
                c->flags |= TENANT_FACE_MOVE;
                if (c->flags & TENANT_GROUND_ASIDE) {
                    c->flags = (c->flags & ~TENANT_GROUND_ASIDE) | TENANT_GROUND;
                }
                if (c->flags2 & TENANT2_SOLID_ASIDE) {
                    c->flags2 &= ~TENANT2_SOLID_ASIDE;
                    c->flags |= TENANT_SOLID;
                }
                c->flags &= ~TENANT_POSED;
                return 0;
            }
        } else {
            c->state = TENANT_OP_FIDGET;
            c->flags &= ~TENANT_FACE_MOVE;
            c->wait = frames * n + 2;
            if (c->flags & TENANT_GROUND) {
                c->flags = (c->flags & ~(TENANT_FACE_MOVE | TENANT_GROUND)) | TENANT_GROUND_ASIDE;
            }
            if (c->flags & TENANT_SOLID) {
                c->flags2 |= TENANT2_SOLID_ASIDE;
                c->flags &= ~TENANT_SOLID;
            }
            c->flags |= TENANT_POSED;
            c->model->motion = 1;
            gChrTenantFidgetSign = 1;
            c->model->frame = 0.0f;
            if (mode == 3) {
                at[1] = c->model->pos[1] + height;
            } else if (mode == 4) {
                speed = step;
                angle = 180 - (s32) (c->model->ang[1] * 360.0 / 65536.0);
                angle += 90;
                if (angle < -360) {
                    angle += 360;
                }
                if (angle > 360) {
                    angle -= 360;
                }
                FieldPolarOffset(speed, 90.0f, angle, at);
                at[0] = c->model->pos[0] + at[0] * speed;
                at[1] = c->model->pos[1];
                at[2] = c->model->pos[2] + at[2] * speed;
            } else if (mode == 5) {
                c->wait = (c->wait & ~3) << 1;
            }
        }
        if (mode == 3) {
            ChrTenantMoveToward(c, at, 0x10, 1);
        } else if (mode == 4) {
            ChrTenantMoveToward(c, at, 6, 1);
        } else if (mode == 5) {
            c->vel[0] = 0;
            c->vel[1] = 0;
            c->vel[2] = 0;
        }
        return 1;
    }
}

/* wakes an occasion */
s32 ChrTenantOpStartOccs(void *ctl, void *c, s32 id, u16 sub) {
    OccsWakeById((id / 100 << 13) + (id % 100 << 8) + sub);
    return 0;
}

/* plays a sound */
s32 ChrTenantOpPlaySe(s32 arg0, s32 arg1, s32 arg2, s32 sound) {
    SndPlay(SndAlloc(sound), sound);
    return 0;
}

/* hides it for good: sets the scenario flag of its record */
s16 ChrTenantOpHide(s32 arg0, TenantChr *c) {
    TenantRecord *record = c->record;
    s16 id;
    u16 flag;

    c->flags &= ~(TENANT_SHOWN | TENANT_ACTIVE);
    id = record->flagId;
    flag = record->flagId;
    if (id != 0) {
        if (id <= 1000) {
            EvtScnrFlagSet((u16)(flag + 0xF80), 1);
        } else {
            EvtScnrFlagSet((u16)(flag + 0x618), 1);
        }
        id = 0;
    }
    return id;
}

/* sets one or two scenario flags */
s32 ChrTenantOpSetFlags(s32 arg0, s32 arg1, s32 first, s32 second) {
    if (first != 0) {
        EvtScnrFlagSet(first & 0xFFFF, 1);
    }
    if (second != 0) {
        EvtScnrFlagSet(second & 0xFFFF, 1);
    }
    return 0;
}

/* leaves the ground */
s32 ChrTenantOpGroundOff(s32 arg0, TenantChr *c) {
    c->flags &= ~TENANT_GROUND;
    return 0;
}

/* stands on the ground again */
s32 ChrTenantOpGroundOn(s32 arg0, TenantChr *c) {
    c->flags |= TENANT_GROUND;
    return 0;
}

/* Turns a character towards an angle, a step of speed degrees a frame. */
s32 ChrTenantOpTurnTo(s32 who, TenantChr *c, s32 target, s32 speed) {
    s32 d;
    s32 dir;
    s32 room[8]; /* matching quirk: the frame has room for them */

    if (c->wait > 0) {
        c->wait--;
        c->dir = (((s32) ((((double) c->turnStep) * 65536.0) / 360.0)) + c->dir) & 0xFFFF;
        return 1;
    }
    if (c->state == TENANT_OP_TURN) {
        c->flags |= TENANT_FACE_MOVE;
        c->state = 0;
        c->wait = 0;
        c->model->ang[1] = ((s32) ((((double) (target - 180)) * 65536.0) / 360.0)) & 0xFFFF;
        c->dir = ((s32) ((((double) target) * 65536.0) / 360.0)) & 0xFFFF;
        return 0;
    }
    if (speed == 0) {
        c->state = 0;
        c->wait = 0;
        c->model->ang[1] = ((s32) ((((double) (target - 180)) * 65536.0) / 360.0)) & 0xFFFF;
        c->dir = ((s32) ((((double) target) * 65536.0) / 360.0)) & 0xFFFF;
        return 0;
    }
    dir = c->dir;
    c->state = TENANT_OP_TURN;
    c->flags &= ~TENANT_FACE_MOVE;
    d = target - ((s32) ((((double) dir) * 360.0) / 65536.0));
    while (d > 360) {
        d -= 360;
    }
    while (d < -360) {
        d += 360;
    }
    if (d > 180) {
        d -= 360;
    } else if (d < -180) {
        d += 360;
    }
    c->wait = __builtin_fabsf((f32) (d / speed));
    c->dir = (dir + ((s32) ((((double) (d % speed)) * 65536.0) / 360.0))) & 0xFFFF;
    if (d > 0) {
        c->turnStep = speed;
    } else {
        c->turnStep = -speed;
    }
    return 1;
}

/* starts the script again */
s32 ChrTenantOpLoop(s32 arg0, TenantChr *c) {
    c->pc = 0;
    return 1;
}
