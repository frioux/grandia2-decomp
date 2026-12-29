/*
 * Drawing a message box's button prompts, and filling a text area.
 */
#include "common.h"
#include "field_msg.h"
#include "field_draw.h"
#include "slots.h"

/* the two prompt arrows, as texture animations */
typedef struct {
    NJS_TEXANIM anim[2];
} Prompts;

/* NJS_SPRITE, but for a union around the angle */
typedef struct {
    NJS_POINT3 p;
    f32 sx, sy;
    union {
        s32 value;
        char byte;
    } ang; /* matching quirk: this store is scheduled differently otherwise */
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} PromptSprite;

/* a textured quad's arrays */
typedef struct {
    NJS_POINT2 *p;
    u32 *col;
    s16 *uv;
    s32 num;
} Quad;

extern Prompts gMsgPromptIcons;
extern u8 gMsgTextPageShown;
extern u8 gFieldShopOpen;
extern u8 gTextTexList[];

/* draws the "more text" prompt at the foot of each box that waits for one */
void MsgBoxDrawPrompts(void) {
    MsgBox *box;
    Prompts prompts = gMsgPromptIcons;
    struct {
        PromptSprite sprite;
        Quad quad;
    } draw;
    NJS_POINT2 v[4];
    u32 colors[4];
    s16 uvs[8];
    s32 i;
    s32 bit = 4;
    if (gFieldShopOpen != 0) {
        return;
    }
    do { /* matching quirk */
    }
    while (0);
    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    draw.sprite.ang.value = 0;
    draw.sprite.tlist = (NJS_TEXLIST *)gTextTexList;
    draw.sprite.tanim = prompts.anim;
    draw.sprite.sx = 1.0f;
    draw.sprite.sy = 1.0f;
    draw.sprite.p.z = 0;
    (*((s32 (**)(u8 *)) njSetTextureSlot))(gTextTexList);
    draw.quad.p = v;
    draw.quad.col = colors;
    draw.quad.uv = uvs;
    draw.quad.num = 4;
    colors[0] = -1;
    box = gMsgBoxes;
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
        if ((box->kind == 0xFF) || (box->flags & (BOX_CLOSING | BOX_REMOVE))) {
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
        if ((flags & bit) && (!(flags & BOX_NEW))) {
            frame = (i == 0) ? (0) : (2);
            if (gMsgTextPageShown == 0) {
                frame++;
            }
            draw.sprite.p.x = v[0].x;
            draw.sprite.p.y = v[0].y;
            prompts.anim[0].texid = frame;
            (*((s32 (**)(PromptSprite *, s32, s32, f32)) njDrawSprite2DSlot))(&draw.sprite, 0, 0x20, -1.2f);
            v[0].x += 504.0f;
            v[1].x = (v[2].x = (v[0].x + 32.0f) - 1.0f);
            draw.sprite.p.x = v[0].x;
            v[3].x += 504.0f;
            draw.sprite.p.y = v[0].y;
            if (EvtScnrFlagGet(0x8DF)) {
                prompts.anim[1].texid = frame + 2;
            } else {
                prompts.anim[1].texid = frame + 6;
            }
            (*((s32 (**)(PromptSprite *, s32, s32, f32)) njDrawSprite2DSlot))(&draw.sprite, 1, 0x20, -1.2f);
        }
    }
}

void TextFill(void *dst, u16 value, s32 size) {
    if (size != size / 32 * 32) { /* matching quirk: both arms are the same */
        memset(dst, value, size);
    } else {
        memset(dst, value, size);
    }
}
