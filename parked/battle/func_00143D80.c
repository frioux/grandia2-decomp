/* Parked: score 6632, 40 bytes short. Draws the battle menu; frame layout and the unit loop differ. */
#include "common.h"

typedef struct {
    f32 sx;
    f32 sy;
    s32 unk8;
    s32 unkC;
    u8 pad[0x10];
} Scale;

typedef struct {
    u8 unk0[0x20];
} Sprite;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 y;
    f32 alpha;
} Box;

typedef struct {
    s32 state;
    u8 unk4[4];
    s32 unk8;
    u8 unkC[8];
    s32 cursor;
    s32 pick;
    u8 unk1C[0xC];
    s32 rows[4];
    s32 title;
    f32 fades[4];
    Box box;
    u8 unk60[0x18];
    Box list;
    u8 unk8C[1];
} Menu;

typedef struct {
    s32 kind;
} Data;

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0xD4];
    Data *data;
    u8 unk124[0xC4];
    s32 unk1E8;
    u8 unk1EC[0x68];
} Unit;

typedef struct {
    u8 unk0[0x23];
    u8 flags;
} Save;

typedef struct {
    u8 unk0[0x14];
    f32 y;
} Screen;

extern Menu *D_00170420;
extern Save D_00164F50;
extern Screen D_00165DD0;
extern Unit D_00161B18[];
extern s32 D_00165640;
extern s32 D_0016572C;
extern u8 D_00161AC0[];
extern void *D_00161AD0;
extern void *D_00161AD4;
extern Sprite D_0016A618[];
extern Sprite D_0016A738[];
extern Sprite D_0016A758[];
extern Sprite D_0016A858[];
extern void func_00118B08(Scale *, Sprite *, f32, f32, f32);
extern void func_0013D898(Box *);
extern void func_0013DDD0(f32, f32, f32, f32, f32, f32);

#define Texture (*(s32 (**)(void *))0x100A14)
#define Blend (*(void (**)(s32))0x100884)
#define Color (*(void (**)(s32, u32))0x1009F4)
#define Alpha (*(void (**)(s32))0x1009F8)
#define Flush (*(void (**)(void))0x100880)

void func_00143D80(void) {
    Menu *menu = D_00170420;
    Box *box;
    Scale scale;
    Scale other;
    Scale big;
    s32 color;
    s16 alpha;
    s32 i;
    s16 i_n1;

    if ((D_00164F50.flags & 0x10) && D_00165640 == 0x80) {
        if (D_00164F50.flags & 0xF) {
            Texture(D_00161AC0);
            Blend(1);
            Color(4, 0xFFFFFFFF);
            scale.sy = 1.0f;
            scale.sx = 1.0f;
            scale.unk8 = 0;
            scale.unkC = 0;
            func_00118B08(&scale, &D_0016A858[D_0016572C], 208.0f, D_00165DD0.y + 416.0f, 5.0f / 13.0f);
            Texture(D_00161AD4);
            Color(2, 0xFFFFFFFF);
            func_00118B08(&scale, &D_0016A618[D_00164F50.flags & 0xF], 64.0f, D_00165DD0.y + 416.0f, 5.0f / 13.0f);
            Flush();
        } else {
            for (i = 0; i < 4; i++) {
                if (D_00161B18[i].state >= 0x40 && D_00161B18[i].unk1E8 == 0) {
                    break;
                }
            }
            if (i >= 4) {
                    Texture(D_00161AC0);
                Blend(1);
                Color(4, 0xFFFFFFFF);
                other.sy = 1.0f;
                other.sx = 1.0f;
                other.unk8 = 0;
                other.unkC = 0;
                func_00118B08(&other, &D_0016A858[D_0016572C], 208.0f, D_00165DD0.y + 416.0f, 5.0f / 13.0f);
                Flush();
            }
        }
    }
    if (menu != 0 && menu->state < 0x20) {
        box = &menu->box;
        func_0013D898(box);
        Blend(1);
        Texture(D_00161AD4);
        color = 0xFFFFFF | ((s32)(box->alpha * 255.0f) << 24);
        Color(2, color);
        scale.sy = 1.0f;
        scale.sx = 1.0f;
        scale.unk8 = 0;
        scale.unkC = 0;
        func_00118B08(&scale, D_0016A758, box->x + 16.0f + 40.0f, box->y + 8.0f + 0.0f, 25.0f / 49.0f);
        if (menu->unk8 < 0x20 && menu->cursor != 1) {
            color = (color & 0xFFFFFF) | ((s32)(box->alpha * 128.0f) << 24);
            Alpha(color);
        }
        func_00118B08(&scale, D_0016A738, box->x + 16.0f + 0.0f, box->y + 8.0f + 42.0f, 25.0f / 49.0f);
        func_00118B08(&scale, &D_0016A618[menu->title], box->x + 16.0f + 80.0f, box->y + 8.0f + 42.0f, 25.0f / 49.0f);
        for (i_n1 = 0; i_n1 < 4; i_n1++) {
            if (menu->fades[i_n1] > 0.0f) {
                if (menu->unk8 < 0x20 && menu->cursor != i_n1 + 2) {
                    alpha = box->alpha * 128.0f * menu->fades[i_n1];
                } else {
                    alpha = box->alpha * 255.0f * menu->fades[i_n1];
                }
                color = (color & 0xFFFFFF) | (alpha << 24);
                Texture(D_00161AD4);
                Color(2, color);
                func_00118B08(&scale, &D_0016A618[menu->rows[i_n1]], box->x + 16.0f + 80.0f, box->y + 8.0f + 84.0f + i_n1 * 36.0f, 25.0f / 49.0f);
                Texture(D_00161AD0);
                Color(i_n1, color);
                func_00118B08(&scale, &D_0016A758[D_00161B18[i_n1].data->kind], box->x + 16.0f + 0.0f, box->y + 8.0f + 84.0f + i_n1 * 36.0f, 0.505050505f);
            }
        }
        Flush();
        if (menu->list.alpha <= 0.0f) {
            if (menu->cursor == 0) {
                func_0013DDD0(box->x + 16.0f + 40.0f + 64.0f, box->y + 8.0f + 0.0f + 16.0f, 64.0f, 16.0f, box->alpha, -1.76f);
            } else if (menu->cursor == 1) {
                func_0013DDD0(box->x + 16.0f + 80.0f + 64.0f, box->y + 8.0f + 42.0f + 16.0f, 64.0f, 16.0f, box->alpha, -1.76f);
            } else {
                func_0013DDD0(box->x + 16.0f + 80.0f + 64.0f, box->y + 8.0f + 84.0f + (menu->cursor - 2) * 36.0f + 16.0f, 64.0f, 16.0f, box->alpha, -1.76f);
            }
        } else {
            box = &menu->list;
            func_0013D898(box);
            Texture(D_00161AD4);
            Blend(1);
            Color(2, 0xFFFFFF | ((s32)(D_00170420->list.alpha * 255.0f) << 24));
            big.sy = 1.0f;
            big.sx = 1.0f;
            box = &D_00170420->list;
            big.unk8 = 0;
            big.unkC = 0;
            func_00118B08(&big, &D_0016A618[0], box->x + 4.0f, box->y + 4.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[1], box->x + 4.0f, box->y + 4.0f + 36.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[2], box->x + 4.0f, box->y + 4.0f + 72.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[3], box->x + 4.0f, box->y + 4.0f + 108.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[4], box->x + 4.0f + 136.0f, box->y + 4.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[5], box->x + 4.0f + 136.0f, box->y + 4.0f + 36.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[6], box->x + 4.0f + 136.0f, box->y + 4.0f + 72.0f, 0.561797752f);
            func_00118B08(&big, &D_0016A618[7], box->x + 4.0f + 136.0f, box->y + 4.0f + 108.0f, 0.561797752f);
            Flush();
            box = &menu->list;
            if (menu->pick < 4) {
                func_0013DDD0(box->x + 4.0f + 64.0f, box->y + 4.0f + menu->pick * 36.0f + 16.0f, 64.0f, 16.0f, box->alpha, -1.76f);
            } else {
                func_0013DDD0(box->x + 4.0f + 136.0f + 64.0f, box->y + 4.0f + (menu->pick - 4) * 36.0f + 16.0f, 64.0f, 16.0f, box->alpha, -1.76f);
            }
        }
    }
}
