#include "common.h"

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
extern u8 D_0023980C;
extern s32 D_00238A98;
extern u8 D_0023A118[];
extern u8 D_0023A308[];
extern f32 D_00246D50[4];
extern s32 D_00246CF0[];
extern s32 ScriptFlagsGet(s32 arg0, s32 arg1);
extern Chr1CBF68 *func_001CEE38(s32 index);
extern s32 func_0021C850(Model1CBF68 *model, s32 arg1);
extern Share1CBF68 *func_0021E8B0(s32 motion);
extern Share1CBF68 *func_0021E870(void);
extern s32 ScriptFlagTestBit(s32 arg0, s32 arg1, s32 arg2);
extern void func_00217190(Model1CBF68 *model);
extern void func_0021BA88(Model1CBF68 *model, s32 arg1, f32 arg2);
extern Chr1CBF68 *func_0020D248(s32 id);
extern s32 func_00214410(void *matrix);
extern void func_002148A8(f32 *v, f32 *out);
extern void func_001CA488(u8 *pos, f32 *v);
extern void func_00216848(Model1CBF68 *model, s32 arg1, s32 frame, s32 *out, f32 time);
extern void func_002093F8(u8 *arg0);
extern s32 func_00209700(void);
extern s32 func_00234278(s32 data);

void func_001CBF68(Args1CBF68 *args) {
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
    if (!(D_0023980C & 1)) {
        return;
    }
    has = ScriptFlagsGet(0x19, 6);
    share = 0;
    lead = func_001CEE38(0);
    motion = func_0021C850(lead->model, 2);
    if (has != 0) {
        share = func_0021E8B0(motion);
        if (share == 0) {
            share = func_0021E870();
            share->model = lead->model;
            share->motion = motion;
            share->refs++;
        }
    }
    loaded = ScriptFlagTestBit(0x19, 0, 1) != 0;
    for (i = 0; i < count; i++) {
        o = func_001CEE38(i);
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
            if (!((D_00238A98 >> i) & 1)) {
                D_00238A98 |= 1 << i;
                continue;
            }
            D_00238A98 &= ~(1 << i);
        }
        func_00217190(o->model);
        if (o->flags & 8) {
            Chr1CBF68 *t;
            (*((void (**)(s32)) 0x100594))(0x2400);
            t = func_001CEE38(0);
            {
                s32 f = *(s16 *)&t->flags;

                func_0021BA88(o->model, (f & 0x800) && (o->flags & 4) ? 0 : 1, 40.0f);
            }
            (*((void (**)(s32)) 0x100594))(0);
        }
    }
    o = func_0020D248(9);
    if (o->flags & 1) {
        m = o->model;
        m->bits &= 0xFF7F;
        if (ScriptFlagTestBit(0x19, 1, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            func_00214410(D_0023A308);
            ((void (*)(s32, void *)) (*((s32 *) 0x1007E8)))(0, share->matrix);
            v = D_00246D50;
            *(v++) = -36.601f;
            *(v++) = 33.399f;
            *v = -9.122f;
            v -= 2;
            v[3] = 1.0f;
            func_002148A8(v, v);
            if (!(o->flags & 0x40)) {
                m->frame = 1;
            }
            func_001CA488(((u8 *) m) + 8, v);
            frame = lead->model->frame;
            time = lead->model->time;
            func_00216848(lead->model, 0, frame, D_00246CF0, time);
            height = D_00246CF0[4];
            func_00216848(lead->model, 1, frame, D_00246CF0, time);
            m->base = lead->model->base + (height + D_00246CF0[4]);
            ((s32 (*)(void)) (*((s32 *) 0x10080C)))();
        }
        func_00217190(m);
    }
    o = func_0020D248(8);
    if (o->flags & 1) {
        if (o->model->handle == 0) {
            func_002093F8(D_0023A118);
            func_00209700();
            work = o->model->work;
            work->loaded = func_00234278(work->data);
            o->model->handle = work->loaded;
        }
        if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
            ((void (*)(void)) (*((s32 *) 0x10087C)))();
            func_00214410(share->matrix);
            if (!(o->flags & 0x40)) {
                o->model->frame = 5;
            }
            func_00217190(o->model);
            ((void (*)(void)) (*((s32 *) 0x10080C)))();
        } else {
            func_00217190(o->model);
        }
    }
}
