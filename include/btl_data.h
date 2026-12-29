/* The battle's data: what a character and an enemy are made of, and the moves,
 * from SYS.AFS and the character and enemy files. Items are field_item.h's.
 *
 * A move, an item's use and an enemy's skill describe a blow in the same words:
 * `kind` what it does (HIT_...), `area` the shape of the area it covers. */
#ifndef BTL_DATA_H
#define BTL_DATA_H

#include "common.h"
#include "field_member.h"
#include "field_item.h"

/* a texture list of the Ninja library */
typedef struct {
    void *file;
    u32 attr;
    u32 address;
} BtlTexName;

typedef struct {
    BtlTexName *names;
    u32 count;
} BtlTexList;

/* kind of a move and of a blow */
#define HIT_HP 1            /* gives health */
#define HIT_MP 2
#define HIT_SP 3
#define HIT_AID 4           /* changes the state of a friend only */
#define HIT_WEAPON 5        /* against the defence, by the attack */
#define HIT_MAGIC 6         /* against the magic defence */
#define HIT_AILMENT 7       /* changes the state of an enemy only */
#define HIT_AID_ALL 8

/* useEffect of a move, an item or an enemy's skill */
#define USE_RESTORE 0xD     /* ends what lowers the boosts */
#define USE_DELAYED 0xE     /* the damage comes later (btlHitStoredDamage) */
#define USE_HASTEN 0x15     /* moves the unit along the turn gauge */
#define USE_CLEAR 0x16      /* ends every boost */
#define USE_LOWER_ONE 0x17  /* one boost, by chance */
#define USE_DRAIN_HP 0x1F   /* gives the attacker a tenth of the damage; 0x28 all of it */
#define USE_DRAIN_MP 0x29   /* the same from the target's mp; to 0x32 */

/* the elements, as in attackType and UnitSheet.resist */
#define ELEMENT_FIRE 0
#define ELEMENT_WIND 1
#define ELEMENT_EARTH 2
#define ELEMENT_THUNDER 3
#define ELEMENT_ICE 4

/* moves below this one are spells */
#define MOVE_SPELLS 0x29

/* a spell or skill of the party (gPartyMoves): the first 0x29 are spells */
typedef struct {
    u8 unk0;
    s8 type;
    u8 name[0x12];
    s16 cost;               /* +0x14 */
    s8 kind;                /* +0x16 */
    s8 area;                /* +0x17 */
    s16 power;              /* +0x18 */
    s16 rate;               /* +0x1A: in percent, `growth` more for each level */
    s16 scope;              /* +0x1C: the size of the area */
    s16 castTime;           /* +0x1E: at level 1, what a charge starts from */
    s16 castTimeBest;       /* +0x20: at the highest level */
    s16 recovery;           /* +0x22: the wait after it starts from this */
    s8 effect;              /* +0x24 */
    u8 unk25;
    s8 antiKind;            /* +0x26: the kind of enemy whose defence it ignores */
    s8 down;                /* +0x27: it knocks down */
    s16 ipDamage;           /* +0x28: how far it pushes the target back on the gauge */
    s16 ipCancel;           /* +0x2A: the same for one it stops in its preparation */
    s16 knockBack;          /* +0x2C */
    s8 attackType;          /* +0x2E: its element */
    s8 attackPower;         /* +0x2F: how much of it is of the element */
    u8 ailments;            /* +0x30: a bit for each */
    s8 ailmentRate;         /* +0x31 */
    s8 boosts[4];           /* +0x32: attack, defence, action, move */
    u8 useEffect;           /* +0x36: something particular it does */
    u8 unk37[0xB];
    s16 growth;             /* +0x42 */
    u8 text[0x28];          /* +0x44 */
} PartyMove; /* 0x6C */

/* a skill of an enemy */
typedef struct {
    u8 name[0x12];
    s16 cost;               /* +0x12: of its sheet's mp */
    s16 cost2;              /* +0x14: of its sheet's sp */
    s8 targets;             /* +0x16 */
    s8 kind;                /* +0x17 */
    s16 power;              /* +0x18 */
    s16 base;               /* +0x1A */
    s16 rate;               /* +0x1C */
    s8 area;                /* +0x1E */
    s8 keep;                /* +0x1F */
    s16 reach;              /* +0x20 */
    s16 radius;
    s16 range;              /* +0x24 */
    s16 time;               /* +0x26 */
    s16 wait;               /* +0x28 */
    s8 move;                /* +0x2A */
    s8 down;                /* +0x2B */
    s16 ipDamage;           /* +0x2C */
    s16 ipCancel;           /* +0x2E */
    s16 knockBack;          /* +0x30 */
    s8 attackType;          /* +0x32 */
    s8 attackPower;
    s8 ailments;            /* +0x34 */
    s8 ailmentRate;
    s8 boosts[4];           /* +0x36 */
    u8 useEffect;           /* +0x3A */
    u8 unk3B;
} EnemySkill; /* 0x3C */

/* what a character is by birth (btlChrParams, by character less 1). Waits are
 * where the turn begins again after an action, 10000 the whole way. */
typedef struct {
    s32 experience;         /* +0x0: that and `equip` for the special battles */
    s16 equip[6];           /* +0x4 */
    s16 patience;           /* +0x10: frames it runs after a target */
    s16 ipDamage;           /* +0x12: of a combo's blow */
    s16 comboWait;          /* +0x14 */
    s16 criticalIpDamage;   /* +0x16 */
    s16 criticalIpCancel;   /* +0x18 */
    s16 criticalWait;       /* +0x1A */
    s16 skillWait;          /* +0x1C */
    s16 itemWait;           /* +0x1E */
    s16 defendWait;         /* +0x20 */
    s16 evadeWait;          /* +0x22 */
    s16 unk24;
    s16 hitDelay;           /* +0x26 */
    s16 castHitDelay;       /* +0x28 */
    u8 comboSp;             /* +0x2A: skill points from a blow */
    u8 criticalSp;
    u8 hitSp;               /* +0x2C: from being hit while it prepares */
    u8 hitSpOther;
    u8 hitSpActing;
    u8 evadeRate;           /* +0x2F */
    u8 evadeRateMoving;     /* +0x30 */
    u8 steadiness;          /* +0x31: percent a blow's push is reduced */
    u8 locks;               /* +0x32: UnitSheet.locks */
    u8 unk33;
    s16 ailmentTime;        /* +0x34 */
    s16 poisonPeriod;
    s16 mpRegenPeriod;      /* +0x38 */
    s16 hpRegenPeriod;
    s16 radius;             /* +0x3C */
    u8 unk3E[2];
    s16 reach;              /* +0x40 */
    s16 reachRadius;
    s16 skillReach;         /* +0x44 */
    s16 skillReachRadius;
    s16 knockBack;          /* +0x48: of a combo's last blow */
    s16 comboKnockBack;     /* +0x4A */
    s16 criticalKnockBack;  /* +0x4C */
    u8 unk4E[2];
} ChrParam; /* 0x50 */

/* one of an enemy's sets of skills to choose between */
typedef struct {
    s8 condition;           /* when this set applies */
    s8 weight[5];
} ActionSet;

/* the numbers an enemy starts with */
typedef struct {
    u8 name[0x12];
    u8 unk12[2];
    s8 nameSprite;          /* +0x14 */
    s8 kind;                /* +0x15: what antiKind means */
    s8 level;               /* +0x16 */
    u8 unk17;
    s32 maxHp;              /* +0x18 */
    s16 maxMp;
    s16 maxSp;
    s16 defense;            /* +0x20 */
    s16 agility;
    s16 moveSpeed;          /* +0x24 */
    s16 magicDefense;
    s16 patience;           /* +0x28 */
    s16 hitDelay;
    s16 castHitDelay;       /* +0x2C */
    s8 evadeRate;
    s8 evadeRateMoving;
    s8 resist[5];           /* +0x30 */
    u8 immunity;            /* +0x35 */
    s8 steadiness;
    s8 locks;
    s16 ailmentTime;        /* +0x38 */
    s16 poisonPeriod;
    s16 mpRegenPeriod;      /* +0x3C */
    s16 hpRegenPeriod;
    s16 radius;             /* +0x40 */
    u8 unk42[2];
    u8 ability;             /* +0x44 */
    u8 unk45[3];
    s32 experience;         /* +0x48: what it is worth */
    s32 skill;
    s32 magic;              /* +0x50 */
    s32 money;              /* +0x54 */
    s16 items[2];           /* +0x58: it may drop */
    s8 itemRates[2];        /* +0x5C: in percent; above 120, tenths more */
    u8 unk5E[2];
    ActionSet patterns[4];  /* +0x60 */
} EnemyTemplate; /* 0x78 */

#endif
