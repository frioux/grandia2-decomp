/* The battle's HUD over the units: damage numbers, health gauges, combo
 * lines and the marks above heads (src/battle/hud*.c). */
#ifndef BTL_HUD_H
#define BTL_HUD_H

#include "common.h"

/* bits of btlHudHideFlags: the parts that are shown */
#define HUD_RADAR 1
#define HUD_TURN_BAR 2
#define HUD_STATUS_PANELS 4
#define HUD_DAMAGE 8
#define HUD_OFF 0x1000

typedef struct {
    f32 x;
    f32 y;
} HudPoint;

typedef struct {
    f32 x, y, z;
} HudVec;

/* how BtlSpriteDraw draws a sprite */
typedef struct {
    f32 scaleX;
    f32 scaleY;
    s32 angle;
    u32 flags;
    s32 colour;
    s32 specular;
    u8 unk18[8];
} HudStyle;

/* one cell of a sprite sheet (0x20 bytes) */
typedef struct {
    u8 unk0[0x20];
} HudSprite;

/* one number flying off a unit */
typedef struct {
    s32 kind;           /* 0 when free; 0x100 and up are effects */
    s32 time;           /* below 0: waiting for the action to end */
    s32 value;
    HudVec world;
    f32 rise;
    f32 scale;
    HudPoint screen;
    HudPoint push;      /* keeps numbers from covering each other */
} HudNumber;

/* a unit's health bar and hit count */
typedef struct {
    s32 hits;           /* below 0 when not shown */
    s32 damage;
    s32 startHealth;
    f32 pop;
    f32 width;
    s32 flash;
    s32 hold;
} HudGauge;

/* one line of the list of finished combos */
typedef struct {
    s32 order;          /* 0 when free, else its place in the list */
    f32 slide;
    f32 y;
    f32 width;
    s32 time;
    s32 hits;
    s32 damage;
    s32 unit;
    s32 name;
} HudCombo;

/* the icons that take turns over a unit's head */
typedef struct {
    s32 state;          /* which bit of `mask` is up */
    s32 time;
    s32 mask;
} HudIcons;

/* a mark over the place a unit stood: evaded or missed */
typedef struct {
    s32 type;
    s32 time;
    f32 x;
    f32 z;
} HudMark;

extern s32 btlHudHideFlags;
extern HudNumber btlHudDamageNums[32];
extern HudGauge btlHudUnitGauges[12];
extern HudCombo btlHudEnemyComboPopups[8];
extern HudCombo btlHudPartyComboPopups[8];
extern HudIcons *btlHudStatusIcons[12];
extern HudIcons *btlHudStatChanges[12];
extern HudMark *btlHudLabelMarks[12];
extern HudMark *btlHudMissMarkers[12];

#endif
