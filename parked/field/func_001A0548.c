/* Not matching yet: score 242 (864 bytes, as the disc). Differences left: the
 * two flag tests are merged or ordered differently, and register and store
 * order in the set-up and the second picture. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s8 state;
    s8 type;
    u8 attr;
    s8 sample;
    s16 voice;
    s16 bank;
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;
    s32 fadeIndex;
    s32 sound;
    s32 gain;
    s32 target;
    s32 duration;
    s32 position;
    s32 pitch;
    s32 doppler;
    u8 unk3C[0x24];
    s32 core;
    s32 userVolume;
} SdHandle;
typedef struct  {
    s8 type;
    u8 attr;
    s8 bank;
    u8 sample;
    union  {
        u32 key;
        struct  {
            u16 duration;
            s16 volume;
        } s;
    } u;
} SdSound;
typedef struct  {
    s8 state;
    s8 type;
    u8 unk2;
    u8 result;
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;
extern SdSound *sdSoundTable;
extern SdHandle *sdFindHandle(s32 handle);

typedef struct  {
    u16 id;
    u8 flags;
    u8 savedPortrait;
    u8 savedWait;
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;
    u8 *script;
} MsgState;
typedef struct  {
    u8 state;
    u8 unk1;
    u16 flags;
    u16 x;
    u16 line;
    u8 rect[4];
    u8 prevX;
    u8 prevLine;
    u8 hasHighlight;
    u8 choice;
    u8 choiceCount;
    u8 pad11[3];
    f32 timer;
    u8 *text;
    u8 *scriptReturn[2];
    u8 *choiceText;
} MsgWindow;
typedef struct  {
    u8 kind;
    u8 flags;
    u8 unk2;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
    u8 pad7;
    u16 width;
    u8 speed;
    u8 padB;
} MsgBox;
typedef struct  {
    u8 face;
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;
    u8 named;
    u16 nameLength;
} MsgPortrait;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;
typedef struct  {
    s8 used;
    u8 flags;
    s16 sound;
    s8 unk4;
    s8 unk5;
    u16 unk6;
} SndSlot;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 count;
    SndSlot *slots;
    s32 unk10;
    struct  {
        s16 sound;
        s16 unk2;
    } voices[16];
} SndManager;
typedef struct  {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;
extern MsgState D_00236CC0;
extern MsgWindow D_00236CE8;
extern MsgChannel D_00236D28[11];
extern MsgBox D_00236CD0[2];
extern MsgPortrait D_00236D10[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *func_0019C260(void);
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
typedef struct  {
    s32 unk0[4];
    s16 frame;
    s16 unk12;
} Icon;
typedef struct  {
    Icon icon[2];
} Icons;
typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef struct  {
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
    do {
    }
    while (0);
    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    draw.quad.unkC = 0;
    draw.quad.scaleY = 1.0f;
    draw.quad.texture = D_002397C8;
    draw.quad.icons = icons.icon;
    draw.quad.scaleX = 1.0f;
    draw.quad.unk0 = 0;
    (*((s32 (**)(u8 *)) njSetTextureSlot))(D_002397C8);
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
            (*((s32 (**)(Point *, s32, s32, f32)) njDrawSprite2DSlot))(&draw.pos, 0, 0x20, -1.2f);
            draw.pos.x = v[0].x + 504.0f;
            v[1].x = (v[2].x = (draw.pos.x + 32.0f) - 1.0f);
            v[0].x = draw.pos.x;
            v[3].x += 504.0f;
            draw.pos.y = v[0].y;
            if (EvtScnrFlagGet(0x8DF)) {
                icons.icon[1].frame = frame + 2;
            } else {
                icons.icon[1].frame = frame + 6;
            }
            (*((s32 (**)(Point *, s32, s32, f32)) njDrawSprite2DSlot))(&draw.pos, 1, 0x20, -1.2f);
        }
    }
}
