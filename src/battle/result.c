/* The result screen after a won battle (include/btl_result.h): opening and leaving it. */
#include "common.h"
#include "btl_result.h"
#include "btl_actor.h"
#include "btl_options.h"
#include "slots.h"
#include "btl_list.h"

extern Actor btlUnits[];

typedef struct {
    s32 experience;
    u8 unk4[0x14];
} Level;

extern s32 btlPhase;
extern Level *gLevelTables;
extern void IpPanelSetMode(s32, s32, s32);
extern u8 btlResultLabelTexts[5][0x12];
extern void TextRender(void *, s32, s32);
extern void *btlVictoryPropTexList;
extern u8 btlResultPortraitTexList[];
extern void BattleFree(void *block);

void BtlResultInit(void) {
    btlResult = 0;
}

void ResultOpen(s32 arg) {
    ResultScreen *screen;
    Actor *unit;
    Panel *box;
    s32 i;
    btlPhase = 2;
    IpPanelSetMode(4, 0x12, 1);
    if (btlSaveStatus.counts[0x51] > 0) {
        btlReward.money *= 2;
    }
    if (btlSaveStatus.counts[0x52] > 0) {
        btlReward.experience *= 2;
    }
    if (btlSaveStatus.counts[0x53] > 0) {
        btlReward.skill *= 2;
    }
    if (btlSaveStatus.counts[0x54] > 0) {
        btlReward.magic *= 2;
    }
    btlResult = BattleAlloc(0x178);
    screen = btlResult;
    screen->state = 0;
    screen->victor = arg;
    screen->experience = btlReward.experience;
    screen->nameX = 1024.0f;
    screen->money = btlReward.money;
    screen->totalX = 1024.0f;
    screen->skill = btlReward.skill;
    screen->titleX = 1024.0f;
    screen->rowY = 1024.0f;
    screen->magic = btlReward.magic;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life > 0 && unit->sheet.level < 99) {
            s32 kind = *(s32 *)btlUnits[i].data - 1;

            screen->left[i] = gLevelTables[kind * 99 + unit->sheet.level].experience - unit->sheet.experience;
        } else {
            screen->left[i] = 0;
        }
        screen->flash[i] = 0;
    }
    screen->boxes[0].width = 544.0f;
    box = &screen->boxes[0];
    box->height = 104.0f;
    box->x = 48.0f;
    box->y = 1024.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
    screen->boxes[1].width = 544.0f;
    box = &screen->boxes[1];
    box->height = 176.0f;
    box->x = 48.0f;
    box->y = 1024.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
    screen->boxes[2].width = 544.0f;
    box = &screen->boxes[2];
    box->height = 176.0f;
    box->x = 1024.0f;
    box->y = 192.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
}

void ResultListsDraw(void) {
    s32 header[0xc];
    ResultScreen *screen = btlResult;
    void *image;
    u8 *line;
    s32 i;
    s32 j;
    line = screen->lines[0];
    image = ((void *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4000);
    *((s32 *) image) = 0;
    ((void (*)(s32 *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(header, image, 0x8902, 0x100, 0x20);
    screen->texture.names = line;
    screen->texture.count = 13;
    i = 13;
    for (; i > 0; i--, line += 0xC) {
        ((void (*)()) (*((s32 *) 0x100A20)))(line, header, i + 0x120, 0x40800000);
    }
    ((s32 (*)()) (*((s32 *) 0x10077C)))(&screen->texture);
    memFree(image);
    ((s32 (*)(BtlTexList *)) (*((s32 *) 0x100A14)))(&screen->texture);
    for (j = 0; (j < 8) && (btlReward.drops[j].count != 0); j++) {
        /* matching quirk */
        do {
        }
        while (0);
        TextRender(&gItems[btlReward.drops[j].item], j, 0x112);
    }
    for (j = 0; j < 5; j++) {
        TextRender(btlResultLabelTexts[j], j + 8, 0x112);
    }
}

void ResultClearPending(void) {
    btlResult->pending = 0;
}

void BtlResultExit(void) {
    ResultScreen *p = btlResult;

    if (p != 0) {
        if (btlVictoryPropTexList != 0) {
            (*(s32 (**)(void *))njReleaseTextureSlot)(btlVictoryPropTexList);
        }
        (*(s32 (**)(void *))njReleaseTextureSlot)(btlResultPortraitTexList);
        (*(s32 (**)(void *))njReleaseTextureSlot)(&p->texture);
        BattleFree(p);
        btlResult = 0;
    }
}

s32 BtlResultIsAtStep(s32 a, s32 b) {
    s32 found;
    found = ((btlResult != 0) && (btlResult->state == a)) && (btlResult->timer == b);
    /* the repeated test in a do-while is what matches the disc's registers */
    do {
        found = ((btlResult != 0) && (btlResult->state == a)) && (btlResult->timer == b);
        return found;
    } while (0);
}
