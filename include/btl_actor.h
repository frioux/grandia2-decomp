/* The twelve units of a battle: four members of the party, eight enemies. */
#ifndef BTL_ACTOR_H
#define BTL_ACTOR_H

#include "common.h"
#include "ninja.h"
#include "btl_data.h"
#include "btl_motion.h"

/* the angle of a direction, a whole turn being 0x10000 */
#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

/* a square root with the function's address read as a word */
#define SQRT(x) (((f32 (*)(f32))*(s32 *)njSqrtSlot)(x))

typedef NJS_VECTOR ActorVec;

/* UnitSheet.status and the ailments of moves */
#define AIL_POISON 0x01
#define AIL_SLEEP 0x02
#define AIL_PARALYSIS 0x04
#define AIL_CONFUSION 0x08
#define AIL_PLAGUE 0x10     /* poison that spreads to the other ailments */
#define AIL_MAGIC_BLOCK 0x20
#define AIL_SKILL_BLOCK 0x40
#define AIL_DOWN 0x80       /* out of the fight */
#define AIL_CURES 0x10000   /* with ailments given to UnitStatusApply: end them */

/* the numbers a unit fights with */
typedef struct {
    void *name;             /* +0x0: the SaveMember or EnemyTemplate, whose name comes first */
    s32 level;
    s32 experience;         /* +0x8 */
    s32 maxHp;              /* +0xC */
    s32 hp;
    s32 maxMp;              /* +0x14 */
    s32 mp;
    s32 maxSp;              /* +0x1C */
    s32 sp;
    s32 magic;              /* +0x24 */
    s32 magicDefense;
    s32 attack;             /* +0x2C */
    s32 defense;
    s32 agility;            /* +0x34 */
    s32 moveSpeed;
    s32 equip[5];           /* +0x3C: weapon, clothes, cap, boots, accessory */
    s32 egg;                /* +0x50: from 700, the egg whose spells it casts */
    s32 skills[6];          /* +0x54 */
    s32 skillLevels[6];     /* +0x6C */
    s32 resist[5];          /* +0x84: to each element, in tens of percent */
    s32 immunity;           /* +0x98: to these ailments */
    s32 status;             /* +0x9C: AIL_... */
    s32 elementLevels[8];   /* +0xA0: of its magic */
    s32 unkC0;              /* raised by skill 20 */
    s32 tactics;            /* +0xC4: how it fights on its own; 0: takes orders */
    f32 pushScale;          /* +0xC8: how far blows push it */
    s32 hitDelay;           /* +0xCC: frames its gauge stops when hit */
    s32 castHitDelay;       /* +0xD0: the same as it prepares an action */
    s32 evadeRate;          /* +0xD4: in percent */
    s32 evadeRateMoving;    /* +0xD8 */
    s32 patience;           /* +0xDC: frames it runs after a target */
    s32 locks;              /* +0xE0: bits 0 to 3 boosts that cannot change,
                             * 0x10: its preparation cannot be stopped */
    s32 boosts[4];          /* +0xE4: -5 to 5: attack, defence, action, move */
    s32 ailmentTimer;       /* +0xF4: until sleep or paralysis ends */
    s32 confusionTimer;
    s32 poisonTimer;        /* +0xFC */
    s32 unk100;
    s32 unk104;
    s32 hpRegenTimer;       /* +0x108 */
    s32 mpRegenTimer;
    s32 ailmentTime;        /* +0x110: what the timers start from */
    s32 poisonPeriod;
    s32 mpRegenPeriod;      /* +0x118 */
    s32 hpRegenPeriod;
    s32 comboLength;        /* +0x120: blows of a combo */
    s32 comboLeft;
    f32 paceScale;          /* +0x128: by the boost of movement */
    s32 drop;               /* +0x12C: an enemy's: an item or purse, and how good a find */
} UnitSheet; /* 0x130 */

/* Actor.life, set by BtlUnitSetState: what the unit is doing */
#define UNIT_NONE 0
#define UNIT_LEFT 1         /* an enemy that is gone */
#define UNIT_DOWN 2
#define UNIT_IN_FIGHT 0x40  /* from here on */
#define UNIT_HIT 0x41
#define UNIT_KNOCKED_DOWN 0x42
#define UNIT_GUARDED 0x43
#define UNIT_EVADE 0x44
#define UNIT_REACTION 0x7F  /* runs `reaction` */
#define UNIT_WAIT 0x80      /* from here on it moves by its own will */
#define UNIT_COMMAND 0x81   /* the player chooses what it does */
#define UNIT_GATHER 0x82    /* the fight is won: to the one who struck last */
#define UNIT_REJOICE 0x83
#define UNIT_DEFEND 0x84
#define UNIT_COMBO 0x85
#define UNIT_CRITICAL 0x86
#define UNIT_CAST 0xA0      /* a spell */
#define UNIT_MOVE 0xA2      /* a member's own skill */
#define UNIT_ITEM 0xA3
#define UNIT_SKILL 0xA5     /* an enemy's */
#define UNIT_RAGE 0xA6
#define UNIT_RAGE_ENDS 0xA7

/* Actor.visible */
#define UNIT_SHOWN 1
#define UNIT_AFTERIMAGE 2
#define UNIT_SHADOW 4
#define UNIT_STAYS_LIT 0x10
#define UNIT_NO_SNAPSHOT 0x20

/* Actor.flags */
#define UNIT_OPEN 1         /* a blow does more */
#define UNIT_GUARDING 4
#define UNIT_ACTIVE 8       /* moves although another unit acts */
#define UNIT_ON_THE_WAY 0x10 /* to another place, waiting for its turn */

/* Actor.options: from equipment and skills */
#define OPTION_NO_TURN 2    /* blows do not turn it */
#define OPTION_WARP 0x100   /* evades by a warp */
#define OPTION_STEADY 0x400 /* blows do not halt it */
#define OPTION_NO_MAGIC 0x800 /* spells do nothing to it */

/* Actor.turnPhase */
#define TURN_WAITING 0      /* for the next command */
#define TURN_PUSHED 1       /* moving back to the start of the gauge */
#define TURN_PREPARING 2    /* from the command to the action */

#define BATTLE_UNITS 12
#define PARTY_UNITS 4
#define NO_UNIT 12          /* btlActingUnit: nobody */
#define NO_SKILL 5          /* Actor.skill: an enemy that has not chosen */

/* btlUnits: 4 members, 8 enemies. `data` depends on which it is. */
typedef struct Actor {
    s32 index;              /* +0x0 */
    s32 owner;              /* +0x4: the enemy it is a part of: that one draws it, and
                             * it falls with it. 0: none */
    s32 visible;            /* +0x8: UNIT_SHOWN... */
    f32 fade;               /* +0xC: 1 solid */
    f32 light[4];           /* +0x10: light of its own, alpha first; every frame */
    NJS_OBJECT *model;      /* +0x20 */
    void *texture;
    Motion *motion;         /* +0x28 */
    Motion *shape;
    void *events;           /* +0x30 */
    void *nextEvents;
    f32 frame;              /* +0x38 */
    f32 speed;
    f32 last;               /* +0x40 */
    f32 end;
    s32 life;               /* +0x48: UNIT_... */
    s32 time;
    s32 state;              /* +0x50 */
    s32 step;
    s32 target;             /* +0x58 */
    s32 attacker;
    u32 flags;              /* +0x60: UNIT_OPEN... */
    u32 options;            /* +0x64: OPTION_... */
    f32 push;               /* +0x68 */
    s32 timer;
    f32 radius;             /* +0x70 */
    s32 skill;              /* +0x74: an enemy's */
    s32 command;            /* +0x78: a member's: in gPartyMoves or gItems */
    s32 level;              /* +0x7C: of the move */
    ActorVec position;      /* +0x80 */
    ActorVec goal;          /* +0x8C */
    ActorVec shake;         /* +0x98 */
    s32 angleX;             /* +0xA4 */
    s32 angle;              /* +0xA8: about the vertical */
    s32 angleZ;
    s32 turning;            /* +0xB0 */
    ActorVec scale;         /* +0xB4 */
    s32 turnPhase;          /* +0xC0: TURN_... */
    f32 gaugePlace;         /* +0xC4: of its mark on the turn gauge */
    f32 charge;             /* +0xC8: the wait for its turn, 1 to 0 */
    f32 rate;
    f32 delay;              /* +0xD0: how far blows have pushed it back */
    f32 delayScale;         /* +0xD4: less with each blow */
    s32 halted;             /* +0xD8: frames its gauge stands still */
    s32 queued;             /* +0xDC: the state it goes to next */
    s32 nextStep;           /* +0xE0 */
    f32 resume;             /* +0xE4 */
    void (*update)();       /* +0xE8: of its state */
    void (*reaction)();     /* +0xEC */
    void (*beforeUpdate)(); /* +0xF0 */
    void (*afterUpdate)();
    void (*beforeDraw)();   /* +0xF8 */
    void (*afterDraw)();
    void (*drawState)();    /* +0x100: these two only while the state lasts */
    void (*draw)();         /* +0x104 */
    f32 vars[4];            /* +0x108: what the state needs to remember */
    void *work;             /* +0x118 */
    s32 *unk11C;
    void *data;             /* +0x120: MemberData or EnemyData */
    UnitSheet sheet;        /* +0x124 */
} Actor; /* 0x254 */

/* `data` of a party member (units 0 to 3; btlParty): its motions stay loaded */
typedef struct {
    s32 character;          /* from 1; 0 for a free record */
    s32 index;
    NJS_OBJECT *model;      /* +0x8 */
    void *module;           /* +0xC: its code */
    SaveMember *record;     /* +0x10 */
    void (*setState)(Actor *unit, s32 state); /* +0x14 */
    void (*setup)();        /* +0x18 */
    void (*start)();        /* +0x1C */
    BtlTexList textures;    /* +0x20 */
    void *weapon;           /* +0x28 */
    void *secondWeapon;
    void *weaponNow;        /* +0x30 */
    void *secondWeaponNow;
    Motion *motions[14];    /* +0x38 */
    void *events[14];       /* +0x70 */
    BtlTexName names[4];   /* +0xA8 */
    BtlTexList *weaponTextures; /* +0xD8 */
    BtlTexList *secondWeaponTextures;
} MemberData; /* 0xE0 */

/* `data` of an enemy (units 4 to 11; btlEnemies): its motions are stand, run,
 * hit, knocked down, fall */
typedef struct {
    s32 kind;               /* from 1; 0 for a free record */
    s32 index;
    NJS_OBJECT *model;      /* +0x8 */
    BtlTexList *textures;
    void *module;           /* +0x10: its code */
    void (*setState)(Actor *unit, s32 state); /* +0x14 */
    void (*setup)();        /* +0x18 */
    void (*start)();        /* +0x1C */
    void (*cleanup)();      /* +0x20 */
    u8 unk24[4];
    Motion *motions[5];     /* +0x28 */
    Motion *shapes[5];      /* +0x3C */
    void *events[5];        /* +0x50 */
    EnemyTemplate template; /* +0x64 */
    EnemySkill skills[5];   /* +0xDC */
} EnemyData; /* 0x208 */

#define MEMBER(unit) ((MemberData *)(unit)->data)
#define ENEMY(unit) ((EnemyData *)(unit)->data)

extern Actor btlUnits[];
extern u32 btlUnitMask;     /* a bit for each unit in the fight */

#endif
