/* The result screen after a won battle (src/battle/result.c). */
#ifndef BTL_RESULT_H
#define BTL_RESULT_H

#include "btl_files.h"
#include "btl_panel.h"

typedef struct {
    s32 count;
    s32 item;               /* index in gItems */
} ResultDrop;

/* btlReward: what the battle has won */
typedef struct {
    s32 experience;
    s32 money;
    s32 skill;
    s32 magic;
    ResultDrop drops[8];
} BtlReward;

typedef struct {
    s32 state;
    s32 timer;              /* +0x4 */
    s32 pending;            /* +0x8: set until the lists are drawn */
    s32 victor;             /* +0xC: the unit that posed */
    f32 nameX;              /* +0x10: where the headings slide in from */
    f32 totalX;
    f32 titleX;
    f32 rowY;
    s32 experience;         /* +0x20: what is still to be counted out */
    s32 money;
    s32 skill;
    s32 magic;
    s32 left[4];            /* +0x30: experience to each member's next level */
    s32 flash[4];           /* +0x40: frames left of the level-up mark */
    Panel boxes[3];         /* +0x50: the party, the spoils, the members */
    u8 lines[13][0xC];      /* +0xD4: the rendered names */
    BtlTexList texture;     /* +0x170: of those lines */
} ResultScreen;

extern BtlReward btlReward;
extern ResultScreen *btlResult;

#endif
