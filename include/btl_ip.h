/* The turn gauge (IP) along the bottom of the screen and the members' panels
 * along the top (src/battle/ip_gauge.c). */
#ifndef BTL_IP_H
#define BTL_IP_H

#include "btl_actor.h"
#include "btl_draw.h"

/* btlIpGauge */
typedef struct {
    f32 flash;              /* of the point where commands are given, 1 to 0 */
    s32 unit;               /* a member whose mark pulses, with its target's in front;
                             * NO_GAUGE_UNIT for none */
    s32 targets;            /* +0x8: a bit for each unit its move would reach */
    s32 shown;
    s32 slide;              /* +0x10: 0 out of sight to 16 */
    f32 y;                  /* +0x14: down from its place */
} IpGauge;

#define NO_GAUGE_UNIT 4

extern IpGauge btlIpGauge;

/* IpPanelSetMode's modes */
#define PANEL_AWAY 0
#define PANEL_UP 1          /* above the screen */
#define PANEL_IN_ROW 0x10   /* at its place, and from here on shown */
#define PANEL_GATHERED 0x11 /* all at the second one's place */
#define PANEL_LEAVES 0x12

/* an ailment's icon on a panel */
typedef struct {
    s32 state;              /* 1 shown, -1 on its way out, 0 none */
    f32 alpha;
    f32 x;                  /* +0x8 */
    f32 scale;
} PanelIcon;

/* a member's panel (btlIpPanels) */
typedef struct {
    s32 mode;               /* PANEL_... */
    s32 shown;
    s32 time;               /* +0x8: in this mode */
    f32 unkC;
    NJS_POINT2 p;           /* +0x10 */
    NJS_POINT2 from;        /* +0x18: where it was when the mode began */
    f32 shakeX, shakeY;     /* +0x20 */
    f32 hp, mp, sp;         /* +0x28: how full the bars are */
    PanelIcon icons[8];     /* +0x34 */
} IpPanel;

extern IpPanel btlIpPanels[PARTY_UNITS];
extern s32 btlIpPanelShake[PARTY_UNITS]; /* frames */

/* RageView.state; IpPanelSetMode sets it for unit 12 */
#define RAGE_FILLS 0
#define RAGE_BREAKS_OUT 1
#define RAGE_RUNS 2
#define RAGE_FADES 3

/* the light around character 3's panel */
typedef struct {
    s32 state;
    f32 scroll;             /* a place on the rim, 0 to 8 */
    f32 level;
} RageView;

extern RageView btlRageGaugeView;

extern void IpInit(void);
extern void BtlHudSetVisible(s32 on);
extern void BtlRadarDraw(void);
extern void IpGaugeSetShown(s32 on);
extern void IpGaugeSetActor(s32 unit);
extern void IpGaugeSetTargets(void);
extern void IpGaugeClearActor(void);
extern void IpGaugeUpdate(void);
extern void IpTurnBarDraw(void);
/* for one member, or for all with a unit from 4 on */
extern void IpPanelSetMode(s32 unit, s32 mode, s32 shown);
extern void IpPanelFrameUpdate(void);
extern void IpStatusPanelsDraw(void);

#endif
