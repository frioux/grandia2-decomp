/* score 2010 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    u16 unk8;
    union  {
        u16 half;
        u8 byte;
    } unkA;
} S216FB0;
typedef struct  {
    u8 pad0[4];
    s32 mask;
    f32 unk8[3];
    f32 unk14[3];
    f32 unk20[3];
    void *matrix;
    u8 pad30[2];
    u16 flags;
    u8 pad34[2];
    u8 active;
    u8 alpha;
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x10];
    f32 vec[3];
    f32 time;
    void *extra;
    u8 pad68[4];
    f32 colour[4];
    void *child;
} S217190;
extern u8 D_0023AF10;
extern u8 D_0023AF11;
extern s8 D_0023AF12;
extern u8 D_0023AF13;
extern s8 D_0023AF14;
extern u8 D_0023AF16;
extern s8 D_0023AF1A;
extern u8 D_0023AF4C;
extern s32 D_0023AF54;
extern s32 D_0023AF58;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE0;
extern s32 D_00239EC4;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern void func_002170A0(void);
extern void func_002148B0();
extern void MtxLoad();
extern void FieldNodeTranslate();
extern void FieldNodeRotate();
extern void FieldNodeScale();
extern S216FB0 *func_00217028(S217190 *, s32);
extern void FieldNodeDraw(void *);
extern void func_002178F0();
extern u8 func_00219428(f32 *, f32);
extern void func_00219698(void);

void func_00217190(S217190 *obj) {
    S216FB0 *motion;
    s32 mask;
    u16 flags;
    s32 found;
    s32 table;
    s32 *frames;
    s32 mode;
    mask = obj->mask;
    if ((!(mask & 8)) && (obj->active != 0)) {
        func_002170A0();
        func_002148B0(obj->matrix);
        (*((void (**)(void)) njPushMatrixExSlot))();
        flags = obj->flags;
        D_0023AF16 = obj->alpha;
        D_0023AF11 = 0;
        D_0023AF13 = (obj->flags >> 3) & 3;
        if (flags & 0x40) {
            D_0023AF11 = 1;
            D_0023AF6C = obj->colour[0];
            D_0023AF70 = obj->colour[1];
            D_0023AF74 = obj->colour[2];
            D_0023AF78 = obj->colour[3];
        }
        if (obj->extra != 0) {
            (*((void (**)(void *)) njSetTextureSlot))(obj->extra);
        }
        if (flags & 0x80) {
            MtxLoad(obj->child);
        }
        if (!(mask & 1)) {
            FieldNodeTranslate(obj->unk8);
        }
        if (!(mask & 2)) {
            FieldNodeRotate(obj->unk14);
        }
        if (!(mask & 4)) {
            D_0023AF10 = 1;
            FieldNodeScale(obj->unk20);
        }
        found = 0;
        if (flags & 0x400) {
            motion = func_00217028(obj, obj->motion);
            if (motion != 0) {
                frames = (s32 *) motion->unk4;
                found = 1;
                table = motion->unk8;
            }
        }
        mode = 2;
        if (flags & 2) {
            goto draw;
        }
        do {
            if (!(obj->time <= 0.0f)) {
                do {
                    mode = D_0023AF28[D_0023AF10 & 1](obj->vec, obj->time);
                }
                while (0);
                if (mode != 0) {
                    draw:
                    D_0023AF12 = 1;
                    D_00239EC4++;
                    if (mode == 2) {
                        D_0023AF12 = 0;
                    }
                    D_0023AF14 = func_00219428(obj->vec, obj->time);
                    func_00219698();
                    func_002148B0(obj->matrix);
                    if (!found) {
                        FieldNodeDraw(obj->matrix);
                    } else {
                        D_0023AF54 = frames[0];
                        D_0023AF58 = ((S216FB0 *) frames)->unk8;
                        D_0023AF4C = ((S216FB0 *) frames)->unkA.byte & 0xF;
                        D_0023AF1A = (((S216FB0 *) frames)->unkA.half >> 6) & 3;
                        (*((void (**)(void *, f32)) func_0025CB18Slot))(frames, obj->frame);
                        D_0023AFE0 = 0;
                        if (table != 0) {
                            D_0023AFE0 = 1;
                            (*((void (**)(s32, f32, s32)) func_002574E8Slot))(table, obj->frame, 0x29);
                        }
                        do {
                        }
                        while (0);
                        func_002178F0(obj->matrix);
                    }
                }
            }
        }
        while (0);
        njPopMatrixEx();
        D_0023AF10 = 0;
    }
}
