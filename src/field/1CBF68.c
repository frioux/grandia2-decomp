#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[0x18];
    s32 base;
    u8 pad1C[0x16];
    u16 bits;
    u8 pad34[4];
    s16 frame;
    u8 pad3A[2];
    void *work;
    f32 time;
    u8 pad44[0x20];
    s32 handle;
} Model1CBF68;
typedef struct  {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    Model1CBF68 *model;
} Chr1CBF68;
typedef struct  {
    s32 refs;
    Model1CBF68 *model;
    s32 motion;
    u8 matrix[1];
} Share1CBF68;
typedef struct  {
    u8 pad0[2];
    s16 count;
} Args1CBF68;
typedef struct  {
    u8 pad0[8];
    s32 loaded;
    u8 padC[0xC];
    s32 data;
} Work1CBF68;
extern u8 gDebugDispFlags;
extern s32 gPartyBlinkMask;
extern u8 gFieldPartyExtraModelPools[];
extern u8 gFieldInvViewMatrix[];
extern f32 gPartyAttachOffset[4];
extern s32 gPartyMotionNodePos[];
extern s32 ScriptFlagsGet(s32 arg0, s32 arg1);
extern Chr1CBF68 *PartyMemberGet(s32 index);
extern s32 ChrModelGetPartByIndex(Model1CBF68 *model, s32 arg1);
extern Share1CBF68 *PartTexFind(s32 motion);
extern Share1CBF68 *PartTexFindFree(void);
extern s32 ScriptFlagTestBit(s32 arg0, s32 arg1, s32 arg2);
extern void ChrModelDraw(Model1CBF68 *model);
extern void ShadowDrawModelOnGround(Model1CBF68 *model, s32 arg1, f32 arg2);
extern Chr1CBF68 *PartyGetMemberById(s32 id);
extern s32 MtxLoad(void *matrix);
extern void MtxTransformFull(f32 *v, f32 *out);
extern void VecCopyDirPartyModel(u8 *pos, f32 *v);
extern void ChrModelGetPartXform(Model1CBF68 *model, s32 arg1, s32 frame, s32 *out, f32 time);
extern void MdlPoolSelect(u8 *arg0);
extern s32 MdlPoolResetData(void);
extern s32 TexListCreate(s32 data);

void PartyDrawPass(Args1CBF68 *args) {
    s32 count = args->count;
    Share1CBF68 *share;
    Chr1CBF68 *lead;
    Chr1CBF68 *o;
    s32 motion;
    s32 has;
    s32 loaded;
    s32 i;
    f32 *v;
    Model1CBF68 *m;
    s32 frame;
    s32 height;
    f32 time;
    Work1CBF68 *work;
    if (!(gDebugDispFlags & 1)) {
        return;
    }
    has = ScriptFlagsGet(0x19, 6);
    share = 0;
    lead = PartyMemberGet(0);
    motion = ChrModelGetPartByIndex(lead->model, 2);
    if (has != 0) {
        share = PartTexFind(motion);
        if (share == 0) {
            share = PartTexFindFree();
            share->model = lead->model;
            share->motion = motion;
            share->refs++;
        }
    }
    loaded = ScriptFlagTestBit(0x19, 0, 1) != 0;
    for (i = 0; i < count; i++) {
        o = PartyMemberGet(i);
        if (o == 0) {
            continue;
        }
        if (loaded) {
            o->flags |= 0x1000;
        }
        if (!(o->flags & 1)) {
            continue;
        }
        if (o->flags & 0x1000) {
            if (!((gPartyBlinkMask >> i) & 1)) {
                gPartyBlinkMask |= 1 << i;
                continue;
            }
            gPartyBlinkMask &= ~(1 << i);
        }
        ChrModelDraw(o->model);
        if (o->flags & 8) {
            Chr1CBF68 *t;
            njControl3D(0x2400);
            t = PartyMemberGet(0);
            {
                s32 f = *(s16 *)&t->flags;

                ShadowDrawModelOnGround(o->model, (f & 0x800) && (o->flags & 4) ? 0 : 1, 40.0f);
            }
            njControl3D(0);
        }
    }
    o = PartyGetMemberById(9);
    if (o->flags & 1) {
        m = o->model;
        m->bits &= 0xFF7F;
        if (ScriptFlagTestBit(0x19, 1, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            MtxLoad(gFieldInvViewMatrix);
            ((void (*)(s32, void *)) (*((s32 *) 0x1007E8)))(0, share->matrix);
            v = gPartyAttachOffset;
            *(v++) = -36.601f;
            *(v++) = 33.399f;
            *v = -9.122f;
            v -= 2;
            v[3] = 1.0f;
            MtxTransformFull(v, v);
            if (!(o->flags & 0x40)) {
                m->frame = 1;
            }
            VecCopyDirPartyModel(((u8 *) m) + 8, v);
            frame = lead->model->frame;
            time = lead->model->time;
            ChrModelGetPartXform(lead->model, 0, frame, gPartyMotionNodePos, time);
            height = gPartyMotionNodePos[4];
            ChrModelGetPartXform(lead->model, 1, frame, gPartyMotionNodePos, time);
            m->base = lead->model->base + (height + gPartyMotionNodePos[4]);
            ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
        }
        ChrModelDraw(m);
    }
    o = PartyGetMemberById(8);
    if (o->flags & 1) {
        if (o->model->handle == 0) {
            MdlPoolSelect(gFieldPartyExtraModelPools);
            MdlPoolResetData();
            work = o->model->work;
            work->loaded = TexListCreate(work->data);
            o->model->handle = work->loaded;
        }
        if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            MtxLoad(share->matrix);
            if (!(o->flags & 0x40)) {
                o->model->frame = 5;
            }
            ChrModelDraw(o->model);
            ((void (*)(void)) (*((s32 *) 0x10080C)))();
        } else {
            ChrModelDraw(o->model);
        }
    }
}
