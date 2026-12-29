/* A unit in battle as its state machines see it. */
#ifndef BTL_ACTOR_H
#define BTL_ACTOR_H

#include "common.h"
#include "btl_motion.h"

/* the angle of a direction, a whole turn being 0x10000 */
#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

/* a square root with the function's address read as a word */
#define SQRT(x) (((f32 (*)(f32))*(s32 *)njSqrtSlot)(x))

typedef struct {
    f32 x, y, z;
} ActorVec;

/* a unit's sheet of numbers: the end of Actor, also handled on its own by the
 * functions that work it out (offsets here are within Actor, from +0x124) */
#define UNIT_SHEET_FIELDS \
    void *name;             /* +0x124: an enemy's EnemyTemplate or a member's \
                             * PartyRecord, each of which starts with it */ \
    s32 unk128;             /* a member's level */ \
    s32 unk12C;             /* a member's experience */ \
    s32 maxHealth;          /* +0x130 */ \
    s32 health; \
    s32 maxPoints;          /* +0x138 */ \
    s32 points; \
    s32 maxPoints2;         /* +0x140 */ \
    s32 points2; \
    s32 unk148; \
    s32 attackSpeed;        /* +0x14C */ \
    s32 unk150; \
    s32 attack;             /* +0x154 */ \
    s32 agility;            /* +0x158 */ \
    s32 moveSpeed; \
    s32 held[4];            /* +0x160: items carried into the fight; the six \
                             * from here on are what is equipped */ \
    s32 item;               /* +0x170: worn, an index in gItems */ \
    s32 egg;                /* +0x174: from 700, the egg whose spells it casts */ \
    s32 skills[6];          /* +0x178: a member's equipped special skills */ \
    s32 skillLevels[6];     /* +0x190 */ \
    s32 resist[5];          /* +0x1A8: to each element */ \
    s32 ailmentResist;      /* +0x1BC */ \
    s32 status;             /* +0x1C0 */ \
    s32 elementLevels[8];   /* +0x1C4 */ \
    s32 sheetLevel;         /* +0x1E4 */ \
    s32 tactics;            /* +0x1E8: how it fights on its own; 0: takes orders */ \
    f32 evade;              /* +0x1EC */ \
    s32 unk1F0; \
    s32 unk1F4; \
    s32 unk1F8; \
    s32 unk1FC; \
    s32 patience;           /* +0x200 */ \
    s32 unk204; \
    s32 boosts[4];          /* +0x208: the stat changes shown over it */ \
    s32 turns;              /* +0x218: left of a bad status */ \
    s32 unk21C; \
    s32 unk220; \
    s32 unk224; \
    s32 unk228; \
    s32 roll1;              /* +0x22C */ \
    s32 roll2; \
    s32 drops[4];           /* +0x234 */ \
    s32 combo;              /* +0x244 */ \
    s32 repeat; \
    f32 paceScale;         /* +0x24C */ \
    s32 unk250;

typedef struct {
    UNIT_SHEET_FIELDS
} ActorSheet;

/* btlUnits: 4 members, 8 enemies. `data` depends on which it is. */
typedef struct Actor {
    s32 index;              /* +0x0 */
    s32 unk4;
    s32 visible;            /* +0x8: bit 0 */
    f32 fade;               /* +0xC */
    ActorVec offset;        /* +0x10 */
    f32 unk1C;
    void *keys;             /* +0x20 */
    void *texture;
    Motion *motion;         /* +0x28 */
    Motion *shape;
    void *events;           /* +0x30 */
    void *nextEvents;
    f32 frame;              /* +0x38 */
    f32 speed;
    f32 last;               /* +0x40 */
    f32 end;
    s32 life;               /* +0x48: below 0x40 it is out of the fight */
    s32 time;
    s32 state;              /* +0x50 */
    s32 step;
    s32 target;             /* +0x58 */
    s32 unk5C;
    u32 flags;              /* +0x60 */
    u32 options;
    f32 push;               /* +0x68 */
    s32 timer;
    f32 radius;             /* +0x70 */
    s32 skill;
    s32 command;            /* +0x78 */
    s32 level;
    ActorVec position;      /* +0x80 */
    ActorVec goal;          /* +0x8C */
    ActorVec shake;         /* +0x98 */
    s32 unkA4;
    s32 angle;              /* +0xA8 */
    s32 unkAC;
    s32 turning;            /* +0xB0 */
    f32 scale[3];           /* +0xB4 */
    s32 unkC0;
    f32 unkC4;
    f32 charge;             /* +0xC8: the wait for its turn */
    f32 rate;
    f32 unkD0;
    f32 unkD4;
    s32 halted;             /* +0xD8 */
    s32 queued;             /* +0xDC: the state it goes to next */
    s32 nextStep;           /* +0xE0 */
    f32 resume;             /* +0xE4 */
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    void (*draw)();         /* +0x104 */
    union {                 /* +0x108: what the state needs to remember */
        struct { f32 wait, brake, unk110, side; } v;
        ActorVec origin;
    } keep;
    void *work;             /* +0x118 */
    s32 *unk11C;
    void *data;             /* +0x120 */
    UNIT_SHEET_FIELDS
} Actor;

/* one of an enemy's sets of actions to choose between */
typedef struct {
    s8 condition;           /* when this set applies */
    s8 weight[5];
} ActionSet;

/* an enemy's skill */
typedef struct {
    u8 unk0[0x12];
    s16 cost;               /* +0x12: of Actor.points */
    s16 cost2;              /* of Actor.points2 */
    s8 targets;             /* +0x16 */
    s8 area;                /* +0x17 */
    u8 unk18[6];
    s8 kind;                /* +0x1E: of the enemy skill, the shape of the area it covers */
    s8 keep;                /* +0x1F */
    s16 reach;              /* +0x20 */
    s16 radius;
    s16 range;              /* +0x24 */
    s16 time;               /* +0x26 */
    s16 wait;               /* +0x28 */
    s8 move;                /* +0x2A: the motion it is cast with */
    u8 unk2B[7];
    s8 element;             /* +0x32 */
    s8 strength;
    u8 unk34[8];
} Skill;

/* an enemy's figures, as its data holds them */
typedef struct {
    u8 unk0[0x16];
    s8 element;             /* +0x16 */
    u8 unk17;
    s32 health;             /* +0x18 */
    s16 points;             /* +0x1C */
    s16 points2;
    s16 attack;
    s16 agility;
    s16 moveSpeed;
    s16 attackSpeed;        /* +0x26 */
    s16 patience;
    s16 unk2A;
    s16 unk2C;
    s8 unk2E;
    s8 unk2F;
    s8 resist[5];           /* +0x30 */
    u8 ailmentResist;
    s8 evade;               /* +0x36: percent */
    s8 unk37;
    s16 drops[4];           /* +0x38 */
    u8 unk40[4];
    u8 ability;             /* +0x44 */
} EnemyTemplate;

/* `data` of an enemy (unit 4 and up): its motions are stand, run, call, act, end */
typedef struct {
    s32 kind;
    u8 unk4[0x24];
    Motion *motions[5];     /* +0x28 */
    Motion *shapes[5];
    void *events[5];        /* +0x50 */
    EnemyTemplate stats;    /* +0x64 */
    s32 experience;         /* +0xAC: what beating it gives */
    s32 coins;
    s32 gold;
    s32 bonus;              /* money, one time in three */
    u8 unkBC[8];
    ActionSet patterns[4];  /* +0xC4 */
    Skill skills[1];        /* +0xDC */
} EnemyData;

/* `data` of a party member (units 0 to 3) */
typedef struct {
    s32 character;          /* 1 and up */
    u8 unk4[0xC];
    s32 sheetKind;          /* +0x10: for ActorCalcPartySheet */
    u8 unk14[0x24];
    Motion *motions[14];    /* +0x38 */
    void *events[14];       /* +0x70 */
} MemberData;

/* a character's fixed figures, btlChrParams[character - 1]; a recovery is the
 * wait after that action, in ten-thousandths of a charge */
typedef struct {
    s32 experience;         /* +0x00 */
    s16 gains[6];           /* +0x04 */
    s16 patience;           /* +0x10 */
    u8 unk12[2];
    s16 comboRecovery;      /* +0x14 */
    u8 unk16[4];
    s16 criticalRecovery;   /* +0x1A */
    s16 magicRecovery;      /* +0x1C */
    s16 itemRecovery;       /* +0x1E */
    s16 defendRecovery;     /* +0x20 */
    s16 moveRecovery;       /* +0x22 */
    u8 unk24[2];
    s16 unk26;              /* to Actor unk1F0 */
    s16 unk28;              /* to Actor unk1F4 */
    u8 comboGain;           /* +0x2A: points a combo's hit earns */
    u8 criticalGain;        /* +0x2B */
    u8 unk2C[3];
    u8 unk2F;               /* to Actor unk1F8 */
    u8 unk30;               /* to Actor unk1FC */
    u8 evade;               /* +0x31: percent */
    u8 unk32;               /* to Actor unk204 */
    u8 unk33;
    s16 drops[4];           /* +0x34 */
    s16 radius;             /* +0x3C */
    u8 unk3E[2];
    s16 comboReach;         /* +0x40 */
    u8 unk42[2];
    s16 criticalReach;      /* +0x44 */
    u8 unk46[0xA];
} ChrParam;

#endif
