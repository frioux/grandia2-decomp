#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec pos;
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[0xC];
    f32 time;
} Model;

typedef struct {
    u8 pad0[2];
    s16 index;
    s8 state;
    u8 pad5;
    s16 unk6;
    s16 flags;
    s8 unkA;
    u8 padB;
    s16 timer;
    s16 unkE;
    f32 speed;
    f32 velX;
    f32 velY;
    f32 velZ;
    s32 heading;
    Model *model;
    s32 unk28;
    s32 moving;
} Member;

extern s8 gLadderDownStartFrames[];
extern s8 gLadderUpStartFrames[];
extern s32 gLadderDirection;
extern void *gPartyTrail;
extern f32 gMemberPartPosition[];
extern Vec chrLadderWork[];
extern s32 gChrLadderAngle;
extern void ObjSetMotionPartyModel(Model *model, s32 motion, f32 time);
extern void ObjSetMotionNumberPartyModel(Model *model, s32 motion);
extern void ObjMotionHoldEndPartyModel(Model *model);
extern s32 PartyGetCount(void);
extern void ChrLadderMotionDelta(Model *model, s32 from, f32 fromArg, f32 toArg, s32 to, Vec *out);
extern void *ChrTrailGet(void *trail, s32 back);
extern void FldObjMoveToDirect(Member *m, void *to, s32 flags, f32 time);
extern void FldObjMoveVelocityDirect(Member *m, void *to, s32 flags, f32 time);
extern void FldMoveCmdGlobalAdd31(Vec *position, f32 time);
extern void FldInputLockSet(s32 arg0, s32 arg1);
extern s32 CamGet(void);
extern void CamLockSet(s32 arg0, s32 arg1);
extern void ChrModelGetPartXform(Model *model, s32 arg1, s32 frame, f32 *out, f32 time);
extern f32 ChrModelMotionLastFrame(Model *model, s32 motion);
extern s32 ChrMotIsEnd(Model *model);

/* a member of the party climbs between the two ends of a ladder */
void PartyMemberUpdateModel(Member *m, s32 order) {
    Vec at;
    Model *model;
    void *to;
    f32 *p;
    f32 angle;
    f32 s;
    f32 c;
    f32 d;
    f32 y;
    f32 low;
    f32 top;
    f32 z;
    double toTop;
    double toLow;
    s32 which;
    s32 flags;

    switch (m->state) {
    case 0:
        m->velX = 0.0f;
        m->velY = 0.0f;
        m->velZ = 0.0f;
        flags = m->flags;
        flags |= 0x40;
        flags &= ~0xC04;
        m->flags = flags;
        ObjSetMotionNumberPartyModel(m->model, 1);
        y = m->model->pos.y;
        top = chrLadderWork[0].y;
        low = chrLadderWork[1].y;
        d = top - y;
        toTop = d;
        if (toTop < 0) {
            toTop = -toTop;
        }
        d = low - y;
        toLow = d;
        if (toLow < 0) {
            toLow = -toLow;
        }
        if (toTop < toLow) {
            gLadderDirection = 1;
        } else {
            gLadderDirection = 0;
        }
        m->state++;
        break;
    case 1:
        if (m->timer != 0) {
            m->timer--;
        } else {
            m->timer = 0;
            m->state++;
        }
        break;
    case 2:
        if (m->timer == 0) {
            angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
            s = -sinf(angle);
            c = -cosf(angle);
            if (gLadderDirection == 0) {
                ChrModelGetPartXform(m->model, 1, 8, gMemberPartPosition, 0.0f);
                which = 1;
                z = gMemberPartPosition[2];
                angle = z - 40.0f;
            } else {
                angle = -40.0f;
                which = 0;
            }
            p = &chrLadderWork[which].x;
            at.x = *p++ + angle * s;
            at.y = *p++;
            at.z = *p + angle * c;
            ObjSetMotionNumberPartyModel(m->model, 2);
            FldObjMoveToDirect(m, &at, 0, 10.0f);
        }
        if (m->moving == 0) {
            m->timer = 0;
            m->state++;
            m->velX = 0.0f;
            m->velY = 0.0f;
            m->velZ = 0.0f;
        } else {
            m->timer++;
        }
        break;
    case 3:
        m->flags &= ~0x80;
        m->heading = gChrLadderAngle;
        m->timer = 0;
        m->state++;
    case 4:
        model = m->model;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                ObjSetMotionNumberPartyModel(model, 8);
                model->time = 0.0f;
                ChrLadderMotionDelta(model, 1, model->time, model->time, 8, &at);
                model->pos.x -= at.x;
                model->pos.y -= at.y;
                model->pos.z -= at.z;
                if (order == 0) {
                    at.x = model->pos.x;
                    at.y = model->pos.y + 180.0f;
                    at.z = model->pos.z;
                    CamLockSet(0, 1);
                    FldMoveCmdGlobalAdd31(&at, 5.0f);
                }
            } else {
                ObjSetMotionNumberPartyModel(model, 5);
                model->time = 0.0f;
            }
            model->flags &= ~0x800;
        }
        if (ChrMotIsEnd(model)) {
            if (order == 0) {
                CamLockSet(0, 0);
            }
            m->timer = 0;
            m->state++;
        } else {
            m->timer++;
        }
        break;
    case 5:
        if (m->timer == 0) {
            m->unkE = 10;
            if (gLadderDirection == 0) {
                ObjSetMotionPartyModel(m->model, 9, gLadderUpStartFrames[m->index]);
            } else {
                ObjSetMotionPartyModel(m->model, 6, gLadderDownStartFrames[m->index]);
            }
            m->model->flags |= 0x800;
        }
        y = m->model->pos.y;
        top = chrLadderWork[0].y;
        low = chrLadderWork[1].y;
        if (gLadderDirection == 0) {
            if (y == top) {
                m->state++;
                m->velY = 0.0f;
                m->timer = 0;
                m->model->pos.y = top;
                break;
            }
            d = top - y;
            if (d < -10.0f) {
                d = -10.0f;
            }
            m->velY = d;
            m->speed = -d;
        } else {
            model = m->model;
            ChrLadderMotionDelta(model, 1, 0.0f, ChrModelMotionLastFrame(model, 7), 7, &at);
            top = low - at.y;
            if (y >= top) {
                m->state++;
                m->velY = 0.0f;
                m->timer = 0;
                if (order == 0) {
                    at.x += model->pos.x;
                    at.y += model->pos.y + 180.0f;
                    at.z += model->pos.z;
                    CamLockSet(0, 1);
                    FldMoveCmdGlobalAdd31(&at, 5.0f);
                }
                break;
            }
            d = top - y;
            if (d > 10.0f) {
                d = 10.0f;
            }
            m->velY = d;
            m->speed = d;
        }
        m->timer++;
        break;
    case 6:
        m->model->flags &= ~0x800;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                ObjSetMotionPartyModel(m->model, 10, 0.0f);
            } else {
                ObjSetMotionPartyModel(m->model, 7, 0.0f);
            }
        }
        if (ChrMotIsEnd(m->model)) {
            m->timer = 0;
            m->state++;
        } else {
            m->timer++;
        }
        break;
    case 7:
        model = m->model;
        if (m->timer == 0) {
            if (gLadderDirection == 0) {
                m->heading += 0x8000;
                angle = m->heading * 6.283184 * 0.0000152587890625;
            } else {
                ChrLadderMotionDelta(model, 1, 0.0f, model->time, 7, &at);
                model->pos.x += at.x;
                model->pos.y += at.y;
                model->pos.z += at.z;
                CamLockSet(0, 0);
                angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
            }
            s = sinf(angle);
            c = cosf(angle);
            ObjSetMotionPartyModel(m->model, 2, 0.0f);
            m->model->flags |= 0x800;
            if (order == 0) {
                m->flags |= 0x484;
                at.x = -s * 10.0f;
                at.y = 0.0f;
                z = -c * 10.0f;
                at.z = z;
                FldObjMoveVelocityDirect(m, &at, 0, 20.0f);
            } else {
                m->flags |= 0x484;
                to = ChrTrailGet(gPartyTrail, order * 5);
                ObjSetMotionPartyModel(m->model, 2, 0.0f);
                FldObjMoveToDirect(m, to, 0, 10.0f);
            }
            m->unk28 = 0;
            m->timer++;
        } else {
            if (m->timer == 8 && order == 0) {
                m->flags |= 0x800;
            }
            if (m->moving == 0) {
                if (order == 0) {
                    m->flags |= 0x800;
                }
                CamGet();
                m->velX = 0.0f;
                m->velY = 0.0f;
                m->velZ = 0.0f;
                flags = m->flags;
                flags &= ~0x40;
                m->flags = flags;
                m->unk6 = 0;
                m->timer = 0;
                m->state = 0;
                m->unkA = 0;
                if (order == PartyGetCount() - 1) {
                    FldInputLockSet(0, 0);
                }
            } else {
                m->timer++;
            }
        }
        break;
    }
    ObjMotionHoldEndPartyModel(m->model);
}
