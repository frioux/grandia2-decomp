/* Not matching yet: score 672 (864 bytes, as the disc). Differences left: the
 * two flag tests are merged or ordered differently, and register and store
 * order in the set-up and the second picture. */
#include "common.h"
#include "field_msg.h"

/* 0x14 bytes; only the picture number is changed here */
typedef struct {
    s32 unk0[4];
    s16 frame;
    s16 unk12;
} Icon;

typedef struct {
    Icon icon[2];
} Icons;

typedef struct {
    f32 x, y;
} Point;

/* a textured quad's description, built on the stack and never submitted */
typedef struct {
    s32 unk0;
    f32 scaleX;
    f32 scaleY;
    s32 unkC;
    void *texture;
    Icon *icons;
    Point *verts;
    s32 *colors;
    s16 *uvs;
    s32 count;
} Quad;

extern Icons D_0023FFF0;
extern u8 D_00236E8D;
extern u8 gFieldShopOpen;
extern u8 D_002397C8[];

#define drawIcon (*(s32 (**)(Point *, s32, s32, f32))0x100614)

void func_001A0548(void) {
    MsgBox *box;
    Icons icons = D_0023FFF0;
    struct  {
        Point pos;
        Quad quad;
    } draw;
    Point v[4];
    u32 colors[4];
    s16 uvs[8];
    s32 i;
    s32 bit = 4;
    if (gFieldShopOpen != 0) {
        return;
    }
    (*((s32 (**)(s32)) 0x100A68))(0);
    (*((void (**)(s32, s32)) 0x100588))(0, 8);
    (*((void (**)(s32, s32)) 0x100588))(1, 6);
    draw.quad.unkC = 0;
    draw.quad.scaleY = 1.0f;
    draw.quad.texture = D_002397C8;
    draw.quad.icons = icons.icon;
    draw.quad.scaleX = 1.0f;
    draw.quad.unk0 = 0;
    (*((s32 (**)(u8 *)) 0x100A14))(D_002397C8);
    draw.quad.verts = v;
    draw.quad.colors = colors;
    draw.quad.uvs = uvs;
    draw.quad.count = 4;
    colors[0] = -1;
    box = D_00236CD0;
    colors[1] = -1;
    colors[2] = -1;
    colors[3] = -1;
    uvs[0] = 0;
    uvs[1] = 0;
    uvs[2] = 0xFF;
    uvs[3] = 0;
    uvs[4] = 0xFF;
    uvs[5] = 0xFF;
    uvs[7] = 0xFF;
    uvs[6] = 0;
    for (i = 0; i < 2; i++, box++) {
        s32 frame;
        u8 flags;
        if ((box->kind == 0xFF) || (box->flags & (0x02 | 0x08))) {
            continue;
        }
        v[0].x = (v[3].x = ((box->left + 1) * 0x10) + (((((box->right - box->left) - 2) * 0x10) - ((s16) box->width)) / 2));
        v[1].x = (v[2].x = (v[0].x + 512.0f) - 1.0f);
        if (box->speed & 1) {
            v[0].y = (v[1].y = ((box->top + 1) * 0x10) + 4);
        } else {
            v[0].y = (v[1].y = (box->top + 1) * 0x10);
        }
        v[2].y = (v[3].y = (v[0].y + 128.0f) - 1.0f);
        flags = box->flags;
        if ((flags & bit) && (!(flags & 0x80))) {
            frame = (i == 0) ? (0) : (2);
            if (D_00236E8D == 0) {
                frame++;
            }
            draw.pos.x = v[0].x;
            draw.pos.y = v[0].y;
            icons.icon[0].frame = frame;
            (*((s32 (**)(Point *, s32, s32, f32)) 0x100614))(&draw.pos, 0, 0x20, -1.2f);
            draw.pos.x = v[0].x + 504.0f;
            v[1].x = (v[2].x = (draw.pos.x + 32.0f) - 1.0f);
            v[0].x = draw.pos.x;
            v[3].x += 504.0f;
            draw.pos.y = v[0].y;
            icons.icon[1].frame = (func_00192360(0x8DF)) ? (frame + 2) : (frame + 6);
            (*((s32 (**)(Point *, s32, s32, f32)) 0x100614))(&draw.pos, 1, 0x20, -1.2f);
        }
    }
}
