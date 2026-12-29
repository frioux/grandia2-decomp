/*
 * Picking a party member: the window, its cursor, and the model that acts it
 * out, after this file's copies of the vector helpers and model accessors.
 */
#include "common.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "ninja.h"
#include "field_partypick.h"
#include "field_pad.h"
#include "field_draw.h"
#include "field_motion.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */
extern s8 gPartyPickOpen;
extern s8 gPartyPickCursor;
extern u8 gPartyPickCount;
extern u16 gPartyPickMessage;
extern u8 gPartyPickSlots[];
extern s8 gPartyPickMotionsStarted;
extern s32 gFieldVSyncTotal;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuPointerAnim[];
extern u32 gPartyPickMotionAPhase; /* the phase of the first motion */
extern s32 gPartyPickMotionAFrames; /* frames into the phase */
extern s32 gPartyPickMotionALoops; /* times the phase has played */
extern PartEvent gPartyPickMotionAEvents[];
extern u32 gPartyPickMotionBPhase; /* the phase of the second motion */
extern s32 gPartyPickMotionBFrames;
extern s32 gPartyPickMotionBLoops;
extern PartEvent gPartyPickMotionBEvents2[];
extern PartEvent gPartyPickMotionBEvents3[];
extern u32 gPartyPickMotionCPhase; /* the phase of the third motion */
extern s32 gPartyPickMotionCFrames;
extern s32 gPartyPickMotionCLoops;
extern PartEvent gPartyPickMotionCEvents2[];
extern PartEvent gPartyPickMotionCEvents3[];
extern s32 gPartyPickMotionDStep; /* step of the gesture */
extern s32 gPartyPickMotionDFrames; /* frames into the step */
extern PartEvent gPartyPickMotionDEvents2[];
extern PartEvent gPartyPickMotionDEvents3[];
extern s32 gPartyPickMotionEStep; /* step of the gesture */
extern s32 gPartyPickMotionEFrames; /* frames into the step */
extern PartEvent gPartyPickMotionEEvents2[];
extern PartEvent gPartyPickMotionEEvents3[];

s32 FogIsOn(void);
void FadeGet(s32 *color, f32 *alpha);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);
void MtxPushMatrix(s32 matrix);
void MtxTransformFull(Vec4 *out, Vec4 *in);
TenantChr *ChrTenantFindById(u8 index);
PartyPickConfig *FldCamConfigGet();
ChrModel *FldObjFindById(s32 id);
s32 ScriptFlagTestBit(s32, s32, s32);
void FldInputLockSet(s32, s32);
extern void MsgRequest(u16, s32);
s32 ChrMotIsEnd(ChrModel *model);
f32 fabsf(f32);

void PartyPickReset(void);
extern void PartyPickInput(PartyPickScreen *screen);
extern void PartyPickDrawCursor(PartyPickScreen *screen);
extern void PartyPickRunMessage(void);
extern void PartyPickAnimate(PartyPickScreen *screen);
void PartyPickMotionA(s32 state, FieldActorModel *pose, s32 arg);
void PartyPickMotionB(s32 state, FieldActorModel *pose, s32 arg);
void PartyPickMotionC(s32 state, FieldActorModel *pose, s32 arg);
void PartyPickMotionD(s32 step, FieldActorModel *model, s32 other);
void PartyPickMotionE(s32 step, FieldActorModel *model, s32 other);
void ObjSetMotion(FieldModel *model, s16 motion, f32 frame);

#define CTypeSize MsgScriptTypeSize
#define VEC_SUFFIX C
#include "field_vec_funcs.h"

void ObjMoveTo(FieldMover *m, NJS_VECTOR *to) {
    f32 x, y, z;

    z = to->z;
    y = to->y;
    x = to->x;
    m->moved.x = x - m->pos.x;
    m->moved.y = y - m->pos.y;
    m->moved.z = z - m->pos.z;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

void ObjMoveToXYZ(FieldMover *m, f32 x, f32 y, f32 z) {
    f32 dx = x - m->pos.x;
    f32 oldY = m->pos.y;
    f32 oldZ = m->pos.z;

    m->moved.z = z - oldZ;
    m->pos.x = x;
    m->moved.x = dx;
    m->moved.y = y - oldY;
    m->pos.y = y;
    m->pos.z = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotation(NJS_OBJECT *o, f32 *degrees) {
    o->ang[0] = degrees[0] * 65536.0 / 360.0;
    o->ang[1] = degrees[1] * 65536.0 / 360.0;
    o->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->ang[0] = x * 65536.0 / 360.0;
    o->ang[1] = y * 65536.0 / 360.0;
    o->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngle(NJS_OBJECT *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScale(NJS_OBJECT *o, NJS_VECTOR *scl) {
    o->scl.x = scl->x;
    o->scl.y = scl->y;
    o->scl.z = scl->z;
}

void ObjSetScaleXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x = x;
    o->scl.y = y;
    o->scl.z = z;
}

void ObjGetPosition(NJS_OBJECT *o, NJS_VECTOR *pos) {
    pos->x = o->pos.x;
    pos->y = o->pos.y;
    pos->z = o->pos.z;
}

void ObjGetPositionXYZ(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos.x;
    *y = o->pos.y;
    *z = o->pos.z;
}

/* The node's angles in degrees. */
void ObjGetRotation(NJS_OBJECT *o, f32 *degrees) {
    degrees[0] = o->ang[0] * 360.0 / 65536.0;
    degrees[1] = o->ang[1] * 360.0 / 65536.0;
    degrees[2] = o->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZ(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->ang[0] * 360.0 / 65536.0;
    *y = o->ang[1] * 360.0 / 65536.0;
    *z = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngle(NJS_OBJECT *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScale(NJS_OBJECT *o, NJS_VECTOR *scl) {
    scl->x = o->scl.x;
    scl->y = o->scl.y;
    scl->z = o->scl.z;
}

void ObjGetScaleXYZ(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl.x;
    *y = o->scl.y;
    *z = o->scl.z;
}

void ObjTranslate(NJS_OBJECT *o, NJS_VECTOR *d) {
    o->pos.x += d->x;
    o->pos.y += d->y;
    o->pos.z += d->z;
}

void ObjTranslateXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->pos.x += x;
    o->pos.y += y;
    o->pos.z += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbit(FieldObj *obj, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = obj->pos[0] - center[0];
    v.y = obj->pos[1] - center[1];
    v.z = obj->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    obj->pos[0] = v.x + center[0];
    obj->pos[1] = v.y + center[1];
    obj->pos[2] = v.z + center[2];
    obj->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    obj->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    obj->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleBy(NJS_OBJECT *o, NJS_VECTOR *s) {
    o->scl.x *= s->x;
    o->scl.y *= s->y;
    o->scl.z *= s->z;
}

void ObjScaleByXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x *= x;
    o->scl.y *= y;
    o->scl.z *= z;
}

void ObjSetAlphaB(FieldObj2 *o, s8 value) {
    o->alpha = value;
}

void ObjGetAlphaB(FieldObj2 *o, s32 *alpha) {
    *alpha = o->alpha;
}

void ObjSetPositionB(FieldObj2 *o, NJS_VECTOR *pos) {
    o->pos[0] = pos->x;
    o->pos[1] = pos->y;
    o->pos[2] = pos->z;
}

void ObjSetPositionXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ObjSetRotationB(FieldObj2 *o, f32 *degrees) {
    o->ang[0] = degrees[0] * 65536.0 / 360.0;
    o->ang[1] = degrees[1] * 65536.0 / 360.0;
    o->ang[2] = degrees[2] * 65536.0 / 360.0;
}

/* The same from three values. */
void ObjSetRotationXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->ang[0] = x * 65536.0 / 360.0;
    o->ang[1] = y * 65536.0 / 360.0;
    o->ang[2] = z * 65536.0 / 360.0;
}

void ObjSetAngleB(FieldObj2 *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScaleB(FieldObj2 *o, NJS_VECTOR *scl) {
    o->scl[0] = scl->x;
    o->scl[1] = scl->y;
    o->scl[2] = scl->z;
}

void ObjSetScaleXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] = x;
    o->scl[1] = y;
    o->scl[2] = z;
}

void ObjGetPositionB(FieldObj2 *o, NJS_VECTOR *pos) {
    pos->x = o->pos[0];
    pos->y = o->pos[1];
    pos->z = o->pos[2];
}

void ObjGetPositionXYZB(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos[0];
    *y = o->pos[1];
    *z = o->pos[2];
}

/* The node's angles in degrees. */
void ObjGetRotationB(FieldObj2 *o, f32 *degrees) {
    degrees[0] = o->ang[0] * 360.0 / 65536.0;
    degrees[1] = o->ang[1] * 360.0 / 65536.0;
    degrees[2] = o->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ObjGetRotationXYZB(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->ang[0] * 360.0 / 65536.0;
    *y = o->ang[1] * 360.0 / 65536.0;
    *z = o->ang[2] * 360.0 / 65536.0;
}

void ObjGetAngleB(FieldObj2 *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScaleB(FieldObj2 *o, NJS_VECTOR *scl) {
    scl->x = o->scl[0];
    scl->y = o->scl[1];
    scl->z = o->scl[2];
}

void ObjGetScaleXYZB(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl[0];
    *y = o->scl[1];
    *z = o->scl[2];
}

void ObjTranslateB(FieldObj2 *o, NJS_VECTOR *d) {
    o->pos[0] += d->x;
    o->pos[1] += d->y;
    o->pos[2] += d->z;
}

void ObjTranslateXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] += x;
    o->pos[1] += y;
    o->pos[2] += z;
}

/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitB(FieldObj2 *obj, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = obj->pos[0] - center[0];
    v.y = obj->pos[1] - center[1];
    v.z = obj->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull(&v, &v);
    obj->pos[0] = v.x + center[0];
    obj->pos[1] = v.y + center[1];
    obj->pos[2] = v.z + center[2];
    obj->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    obj->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    obj->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

void ObjScaleByB(FieldObj2 *o, NJS_VECTOR *s) {
    o->scl[0] *= s->x;
    o->scl[1] *= s->y;
    o->scl[2] *= s->z;
}

void ObjScaleByXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] *= x;
    o->scl[1] *= y;
    o->scl[2] *= z;
}

void ObjSetMotion(FieldModel *model, s16 motion, f32 frame) {
    model->motion = motion;
    model->frame = frame;
}

void ObjSetMotionNumber(FieldModel *model, s16 motion) {
    model->motion = motion;
}

f32 ObjGetMotionFrame(FieldModel *model) {
    return model->frame;
}

void ObjSetMotionFrame(FieldModel *model, f32 frame) {
    model->frame = frame;
}

/* Keeps the animation frame inside its motion. */
void ObjMotionHoldEnd(ChrModel *model) {
    ChrMotion *motion = ChrModelGetMotion(model, model->motion);
    f32 end;

    if (motion != 0) {
        if (model->attr & CHR_MODEL_LOOP) {
            end = model->frame + 2.0f;
            if (motion->frames <= end) {
                model->frame = motion->frames - 2.0f;
            }
        } else {
            end = model->frame + 1.0f;
            if (motion->frames <= end) {
                model->frame = motion->frames - 1.0f;
            }
        }
    }
}

f32 ObjMotionLastFrame(ChrModel *model) {
    ChrMotion *motion = ChrModelGetMotion(model, model->motion);

    if (motion == 0) {
        return -1.0f;
    }
    return motion->frames - 2;
}

void ObjSetFlags(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->flags |= bits;
        return;
    }
    model->flags &= ~bits;
}

void ObjSetMotionFlags(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->motion |= bits;
        return;
    }
    model->motion &= ~bits;
}

void PartyPickReset(void) {
    gPartyPickOpen = 0;
    gPartyPickCursor = 0;
    gPartyPickCount = 0;
    gPartyPickMessage = 0;
}

/* marks the members of the screen out, to be picked from */
void PartyPickOpen(PartyPickScreen *screen) {
    u32 i;
    s32 value;
    PartyPickConfig *party;

    gPartyPickOpen = 1;
    gPartyPickMotionsStarted = 0;
    value = 0;
    gPartyPickCount = value;
    party = FldCamConfigGet();
    screen->mode = ScriptFlagTestBit(0x1E, 1, 1);
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->model[i] = 0;
        if (who != 0xFF) {
            u8 *slot = gPartyPickSlots + who;

            if (screen->mode == 0) {
                TenantChr *tenant = ChrTenantFindById(party->member[*slot].chr);

                if (tenant != 0) {
                    ChrModel *effect;
                    u32 offset;

                    tenant->flags2 &= ~TENANT2_AI;
                    tenant->flags |= TENANT_SHOWN | TENANT_ACTIVE | TENANT_POSED | TENANT_PRESENT;
                    screen->model[i] = tenant->model;
                    effect = FldObjFindById(((u8 *) party + (offset = *slot * 2))[0x41]);
                    if (effect != 0) {
                        value = ~8;
                        effect->flags &= value;
                    }
                }
            } else {
                FieldActor *object = PartyGetMemberById(who);

                if (object != 0) {
                    screen->model[i] = object->model;
                }
            }
            gPartyPickCount++;
        }
    }
    FldInputLockSet(0, 1);
}

static inline void TenantClearFlags(TenantChr *tenant, s32 flags) {
    tenant->flags &= ~flags;
}

/* Shows the members again, without the flags PartyPickOpen gave them. */
void PartyPickClose(PartyPickScreen *screen) {
    u32 i;
    PartyPickConfig *party = FldCamConfigGet();

    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->model[i] = NULL;
        if (who != 0xFF && screen->mode == 0) {
            u8 *slot = gPartyPickSlots + who;
            TenantChr *tenant = ChrTenantFindById(party->member[*slot].chr);

            if (tenant != NULL) {
                ChrModel *effect;

                TenantClearFlags(tenant, TENANT_SHOWN);
                TenantClearFlags(tenant, TENANT_ACTIVE);
                TenantClearFlags(tenant, TENANT_POSED);
                tenant->flags2 |= TENANT2_AI;
                effect = FldObjFindById(party->member[*slot].chr);
                if (effect != NULL) {
                    effect->flags |= 8;
                }
            }
        }
    }
    PartyPickReset();
    FldInputLockSet(1, 0);
}

void PartyPickTick(PartyPickScreen *screen) {
    if (gPartyPickOpen != 0) {
        PartyPickInput(screen);
        PartyPickDrawCursor(screen);
        PartyPickRunMessage();
        PartyPickAnimate(screen);
    }
}

/* left and right move the cursor; A asks for the message of the member under it */
void PartyPickInput(PartyPickScreen *screen) {
    if (gMsg.id == MSG_NONE) {
        if (gFieldPad->pressed & PAD_LEFT) {
            if ((s8)--gPartyPickCursor < 0) {
                gPartyPickCursor = gPartyPickCount - 1;
            }
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            if ((s8)++gPartyPickCursor > (s8)gPartyPickCount - 1) {
                gPartyPickCursor = 0;
            }
        }
        if (gFieldPad->pressed & PAD_A) {
            s32 message = screen->member[gPartyPickCursor] + 0x4800;
            gPartyPickMessage = message;
        }
    }
}

/* draws the pointer over the member, bobbing */
void PartyPickDrawCursor(PartyPickScreen *screen) {
    NJS_SPRITE sprite;
    NJS_POINT2 point;
    s32 who;

    who = screen->member[gPartyPickCursor];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuPointerAnim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    if (who != 0xFF) {
        FieldActorModel *model = screen->model[gPartyPickCursor];

        if (model != 0) {
            if (EvtScnrFlagGet(0x8F4) != 0 && gPartyPickCursor == 0) {
                sprite.p.x = model->pos[0] + 16.0f;
            } else {
                sprite.p.x = model->pos[0] + 16.0f;
            }
            sprite.p.y = model->pos[1] + 200.0f + njRoundOff(
                                                              fabsf((f32)((gFieldVSyncTotal % 72) / 3) - 12.0f));
            sprite.p.z = model->pos[2];
        }
    }
    ScreenUnscalePoint(0, &sprite, &point);
    sprite.p.x = point.x;
    sprite.p.y = point.y;
    if (EvtScnrFlagGet(0x8F4) != 0 && gPartyPickCursor == 0) {
        sprite.ang = 0;
        sprite.p.x -= 32.0f;
        DrawSprite2D(&sprite, 1, -2.1f, 0x21);
    } else {
        sprite.ang = 0x4000;
        DrawSprite2D(&sprite, 0, -2.1f, 0x21);
    }
}

void PartyPickRunMessage(void) {
    if (gPartyPickMessage != 0) {
        MsgRequest(gPartyPickMessage, 0);
        gPartyPickMessage = 0;
    }
}

/* Runs the motion of each of the four members on the screen. The first call
 * starts them over. */
void PartyPickAnimate(PartyPickScreen *screen) {
    s32 state;
    s32 i;
    PartyPickConfig *party;

    if (gPartyPickMotionsStarted == 0) {
        state = 0;
        gPartyPickMotionsStarted++;
    } else {
        state = 1;
    }
    party = FldCamConfigGet();
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];
        u8 *slot = gPartyPickSlots + who;
        TenantChr *tenant = ChrTenantFindById(party->member[*slot].chr);

        if (tenant != 0) {
            FieldActorModel *pose = tenant->model;
            void *effect = FldObjFindById(party->member[*slot].obj);

            if (pose != 0 && effect != 0) {
                switch (who) {
                case 1:
                    PartyPickMotionA(state, pose, effect);
                    break;
                case 2:
                    PartyPickMotionB(state, pose, effect);
                    break;
                case 4:
                    PartyPickMotionC(state, pose, effect);
                    break;
                case 5:
                    PartyPickMotionD(state, pose, effect);
                    break;
                case 6:
                    PartyPickMotionE(state, pose, effect);
                    break;
                }
            }
        }
    }
}

/* Shows or hides a part of a model. */
void ChrModelSetPartVisible(void *model, s32 part, s32 show) {
    FieldNode *found;

    if (model != NULL) {
        if (show != 0) {
            found = ChrModelFindPart(model, part);
            if (found != NULL) {
                found->state &= ~FIELD_NODE_NO_DRAW;
            }
        } else {
            found = ChrModelFindPart(model, part);
            if (found != NULL) {
                found->state |= FIELD_NODE_NO_DRAW;
            }
        }
    }
}

/* Plays motions 1, 2, 3 (three times), 4, 3 (four times), 4 on `pose` and then
 * repeats the last two. `state` 0 starts over. */
void PartyPickMotionA(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionAPhase = 0;
        gPartyPickMotionAFrames = 0;
    }
    switch (gPartyPickMotionAPhase) {
    case 0:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionAFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionAFrames = 0;
            gPartyPickMotionAPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionAEvents, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 2:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        if (gPartyPickMotionALoops < 2) {
            gPartyPickMotionALoops++;
            break;
        }
        gPartyPickMotionALoops = 0;
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 3:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 4:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        if (gPartyPickMotionALoops < 3) {
            gPartyPickMotionALoops++;
            break;
        }
        gPartyPickMotionALoops = 0;
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 5:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase = 4;
        break;
    }
}

/* As PartyPickMotionA, with the second records and state. */
void PartyPickMotionB(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionBPhase = 0;
        gPartyPickMotionBFrames = 0;
    }
    switch (gPartyPickMotionBPhase) {
    case 0:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionBFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionBFrames = 0;
            gPartyPickMotionBPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents2, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 2:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        if (gPartyPickMotionBLoops < 2) {
            gPartyPickMotionBLoops++;
            break;
        }
        gPartyPickMotionBLoops = 0;
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 3:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 4:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        if (gPartyPickMotionBLoops < 3) {
            gPartyPickMotionBLoops++;
            break;
        }
        gPartyPickMotionBLoops = 0;
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 5:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase = 4;
        break;
    }
}

/* As PartyPickMotionA, with the third records and state. */
void PartyPickMotionC(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionCPhase = 0;
        gPartyPickMotionCFrames = 0;
    }
    switch (gPartyPickMotionCPhase) {
    case 0:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionCFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionCFrames = 0;
            gPartyPickMotionCPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents2, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 2:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        if (gPartyPickMotionCLoops < 2) {
            gPartyPickMotionCLoops++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 3:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 4:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        if (gPartyPickMotionCLoops < 3) {
            gPartyPickMotionCLoops++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 5:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase = 4;
        break;
    }
}

/* As PartyPickMotionA, for the member five: motions 1, 2 and then 3 again and again. */
void PartyPickMotionD(s32 step, FieldActorModel *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        gPartyPickMotionDStep = gPartyPickMotionDFrames = 0;
    }
    switch (gPartyPickMotionDStep) {
    case 0:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 1, 0.0f);
        }
        gPartyPickMotionDFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionDFrames = 0;
            gPartyPickMotionDStep++;
        }
        break;
    case 1:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionDEvents2, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionDFrames++;
            break;
        }
        gPartyPickMotionDFrames = 0;
        gPartyPickMotionDStep++;
    case 2:
        if (gPartyPickMotionDFrames == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionDEvents3, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionDFrames++;
        } else {
            gPartyPickMotionDFrames = 0;
        }
        break;
    }
}

/* As PartyPickMotionA, for the member six: motions 1, 2 and then 3 again and again. */
void PartyPickMotionE(s32 step, FieldActorModel *model, s32 other) {
    f32 a;
    f32 b;

    if (step == 0) {
        gPartyPickMotionEStep = gPartyPickMotionEFrames = 0;
    }
    switch (gPartyPickMotionEStep) {
    case 0:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 1, 0.0f);
        }
        gPartyPickMotionEFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionEFrames = 0;
            gPartyPickMotionEStep++;
        }
        break;
    case 1:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionEEvents2, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionEFrames++;
            break;
        }
        gPartyPickMotionEFrames = 0;
        gPartyPickMotionEStep++;
    case 2:
        if (gPartyPickMotionEFrames == 0) {
            ObjSetMotion(model, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionEEvents3, model->frame, model, other);
        if (!ChrMotIsEnd(model)) {
            gPartyPickMotionEFrames++;
        } else {
            gPartyPickMotionEFrames = 0;
        }
        break;
    }
}

/* Plays the events of `frame` on the models `first` and `second`. */
void MotionPartEventsRun(PartEvent *event, f32 frame, void *first, void *second) {
    while (event->frame != 0xFFFF) {
        if (fabsf((s16)event->frame - frame) < 0.01f) {
            void *model = event->second == 0 ? first : second;

            if (!(event->flags & 0xFE)) {
                ChrModelSetPartVisible(model, event->part, ~event->flags & 1);
            }
        }
        if (frame + 1.0f < (s16)event->frame) {
            break;
        }
        event++;
    }
}
