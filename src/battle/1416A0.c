#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    u8 unk0[0x12];
} Name;

typedef struct {
    s8 unk0[0x3C];
} Skill;

typedef struct {
    u8 unk0[0xDC];
    Skill skills[1];
} Kind;

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0x28];
    s32 skill;
    s32 move;
    u8 unk7C[0x60];
    s32 previous;
    u8 unkE0[0x40];
    Kind *kind;
    u8 *label;
    u8 unk128[0xC];
    s32 hp;
} Actor;

typedef struct {
    u8 unk0[8];
    f32 rise;
    f32 x;
    f32 alpha;
} Panel;

typedef struct {
    u32 state;
    s32 timer;
    f32 slide;
    s32 hidden;
    Actor *actor;
    u8 unk14[0x18];
    u8 image[8];
    Panel panel;
} Popup;

typedef struct {
    u8 unk0[2];
    u8 name[0x6A];
} Move;

typedef struct {
    u8 name[0x50];
} Item;

extern Popup *btlCaption;
extern Move *gPartyMoves;
extern Item *gItems;
extern u8 D_001694C2[];
extern u8 D_001694D4[];
extern u8 D_00169420[];
extern u8 D_00168B20[][0x12];
extern void ActionPopupSetColours(Panel *, Actor *);
extern void TextRender(u8 *, s32, s32);
extern void BattleFree(void *);

void BtlCaptionUpdate(void) {
    Popup *popup = btlCaption;
    Panel *panel;
    Actor *actor;
    s32 action;
    f32 ease;

    if (popup == 0) {
        return;
    }
    panel = &popup->panel;
    switch (popup->state) {
    case 0:
        panel->alpha = 0.0f;
        ActionPopupSetColours(panel, popup->actor);
        popup->timer = 0;
        popup->state++;
    case 1:
        if (++popup->timer >= 4) {
            SLOT(void (*)(u8 *), 0x100A14)(popup->image);
            if (popup->actor->index >= 4) {
                TextRender(popup->actor->label, 0, 0x112);
            }
            actor = popup->actor;
            action = actor->state < 0x80 ? actor->previous : actor->state;
            if (actor->index < 4) {
                if ((u32)(action - 0xA0) < 3) {
                    TextRender(gPartyMoves[actor->move].name, 1, 0x12);
                } else if (action == 0xA3) {
                    TextRender(gItems[actor->move].name, 1, 0x12);
                } else if (actor->hp <= 0) {
                    TextRender(D_001694C2, 1, 0x12);
                } else {
                    TextRender(D_00168B20[action], 1, 0x12);
                }
            } else {
                if (actor->skill >= 5) {
                    TextRender(D_00169420, 1, 0x12);
                } else if (popup->hidden != 0) {
                    TextRender(D_001694D4, 1, 0x12);
                } else {
                    TextRender((u8 *)&actor->kind->skills[actor->skill], 1, 0x12);
                }
            }
            popup->state = 0x10;
        }
        break;
    case 0x10:
        popup->state++;
        panel->rise = 24.0f;
        popup->timer = 0;
    case 0x11:
        if (++popup->timer >= 0x11) {
            panel->x = 304.0f;
            panel->alpha = 1.0f;
            popup->state++;
            popup->slide = 0.0f;
        } else {
            ease = SLOT(f32 (*)(s32), 0x100A44)(popup->timer << 10);
            panel->x = 304.0f - (1.0f - ease) * 64.0f;
            panel->alpha = popup->timer * 0.0625f;
            popup->slide = -((0x10 - popup->timer) * 8.0f);
        }
        break;
    case 0x20:
        popup->timer = 0;
        popup->state++;
    case 0x21:
        if (++popup->timer >= 4) {
            SLOT(void (*)(u8 *), 0x1008AC)(popup->image);
            BattleFree(popup);
            btlCaption = 0;
        }
        break;
    }
}
