#include "common.h"

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad30[2];
    u16 drawFlags;
    u8 pad34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 pad2E[4];
    u16 drawFlags;
    void *parts;
    u8 pad38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct ChrFaceAnim;
struct ChrEnemyWork;
struct ChrMotTable;
struct ChrObj;
struct ChrTenantArea;
struct ChrTenantTrack;
struct ChrTrail;
struct FldCharDef;
struct FldEncGroup;
struct FldHpGauge;
struct FldMoveCmd;

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct ChrFaceAnim {
    u8 face;
    u8 mode;
    u16 blinkStep;
    u16 blinkTimer;
    u16 stepTimer;
    s32 *faces;
} ChrFaceAnim;



struct ChrTenantArea;

struct ChrTrail;

struct ChrTenantTrack;

struct FldMoveCmd;

struct ChrObj;

typedef struct ChrMotTable {
    s32 count;
    s32 slots[63];
} ChrMotTable;

typedef struct FldCharDef {
    s32 kind;
    u16 seInterval;
    s16 seIntervalRand;
    s16 se;
    s16 alertSe;
    u8 cost;
    u8 padD[7];
    u8 unk14;
    u8 unk15;
    u8 pad16[2];
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} FldCharDef;

typedef struct FldEncSlot {
    u16 defNo;
    u16 kind;
    u8 count;
    u8 level;
} FldEncSlot;

typedef struct FldEncGroup {
    u8 cost;
    u8 count;
    FldEncSlot slots[4];
} FldEncGroup;

typedef struct ChrEnemyWork {
    FldEncGroup *group;
    FldCharDef *charDef;
    s16 unk8;
    s16 range;
    s16 fov;
    s16 unkE;
    s16 flagId;
    s16 seTimer;
    u8 pad14[8];
    u16 flags;
    u8 pad1E[0x22];
} ChrEnemyWork;

typedef struct FldHpGauge {
    u8 flag;
    u8 pad1[3];
    f32 animT;
    s32 shown;
    s32 cur;
    s32 max;
} FldHpGauge;

typedef struct ChrLook {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} ChrLook;

typedef struct ChrObj {
    s16 unk0;
    s16 chrId;
    u16 aiMode;
    u16 collMask;
    s32 actFlags;
    s16 flags;
    s16 opTimer;
    s16 id;
    u8 stunAnim;
    u8 stunSpin;
    u8 unk14;
    u8 ctrlMode;
    u8 ladderState;
    u8 pad17;
    u8 unk18;
    u8 unk19;
    u8 stunTimer;
    u8 stunState;
    u8 pad1C[2];
    s16 unk1E;
    u8 pad20[8];
    s32 unk28;
    u32 blinkTimer;
    f32 speed;
    f32 radius;
    f32 unk38;
    f32 leaderDist;
    f32 unk40;
    f32 unk44;
    f32 motSpeed;
    s32 htaArea;
    s32 moveDir;
    s32 heading;
    s32 headingDeg;
    s8 area;
    s8 opState;
    s8 opPc;
    u8 mot;
    struct GphModel *model;
    struct FldMoveCmd *moveCmds;
    ChrMotTable *motTable;
    struct ChrTrail *trail;
    ChrEnemyWork *sense;
    ChrFaceAnim faceAnim;
    struct ChrTenantTrack *tracks[8][7];
    struct ChrTenantArea *areas[8];
    FVECTOR vel;
    FVECTOR unk190;
    FVECTOR moveTarget;
    u8 pad1B0[0x10];
    FVECTOR unk1C0;
    FldHpGauge hpGauge;
    ChrLook look[2];
    u16 wallHitMax;
    u8 pad226[2];
    u32 wallHits[0x142];
} ChrObj;

typedef struct OccChrFlags {
    s16 target;
    s16 id;
    s8 op[11];
} OccChrFlags;
typedef struct Chr {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    u8 *model;
    u8 pad10[8];
    s32 vel[3];
} Chr;

typedef struct ChrEnemy {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    u8 padC[0x18];
    u8 *model;
} ChrEnemy;

Chr *func_001D51C8(s16);
ChrEnemy *func_0020D248(s16);
ChrEnemy *func_001CEE38(s16);

void OccChrFlagsForward(u8 *arg0) {
    OccChrFlags *a = (OccChrFlags *)((u8 *)(arg0) + 0x20);
    Chr *o;
    ChrEnemy *p;

    switch (a->target) {
    case 0:
        o = func_001D51C8(a->id);
        if (o == 0) {
            break;
        }
        if (a->op[0] == 1) {
            o->flags |= 0x8;
        } else if (a->op[0] == 2) {
            o->flags &= ~0x8;
        }
        if (a->op[1] == 1) {
            o->flags |= 0x4;
        } else if (a->op[1] == 2) {
            o->flags &= ~0x4;
        }
        if (a->op[2] == 1) {
            o->flags |= 0x400;
        } else if (a->op[2] == 2) {
            o->flags &= ~0x400;
        }
        if (a->op[3] == 1) {
            o->flags |= 0x800;
        } else if (a->op[3] == 2) {
            o->flags &= ~0x800;
        }
        if (a->op[4] == 1) {
            *(u16 *)(o->model + 0x32) &= ~2;
        } else if (a->op[4] == 2) {
            *(u16 *)(o->model + 0x32) |= 2;
        }
        if (a->op[5] == 1) {
            o->flags |= 0x80;
        } else if (a->op[5] == 2) {
            o->flags &= ~0x80;
        }
        if (a->op[6] == 1) {
            o->flags |= 0x20;
        } else if (a->op[6] == 2) {
            o->flags &= ~0x20;
        }
        if (a->op[7] == 1) {
            o->flags &= ~0x1002;
        } else if (a->op[7] == 2) {
            o->flags |= 0x1002;
        }
        if (a->op[8] == 1) {
            o->actFlags |= 1;
        } else if (a->op[8] == 2) {
            o->vel[0] = 0;
            o->actFlags &= ~1;
            o->vel[1] = 0;
            o->vel[2] = 0;
        }
        if (a->op[9] == 1) {
            o->flags |= 0x200;
        } else if (a->op[9] == 2) {
            o->flags &= ~0x200;
        }
        if (a->op[10] == 1) {
            o->actFlags &= ~2;
        } else if (a->op[10] == 2) {
            o->actFlags |= 2;
        }
    case 1:
    case 2:
        if (a->target == 1) {
            p = func_0020D248(a->id);
        } else if (a->target == 2) {
            p = func_001CEE38(a->id);
        } else {
            break;
        }
        if (p == 0) {
            break;
        }
        if (a->op[0] == 1) {
            p->flags |= 0x8;
        } else if (a->op[0] == 2) {
            p->flags &= ~0x8;
        }
        if (a->op[1] == 1) {
            p->flags |= 0x4;
        } else if (a->op[1] == 2) {
            p->flags &= ~0x4;
        }
        if (a->op[2] == 1) {
            p->flags |= 0x400;
        } else if (a->op[2] == 2) {
            p->flags &= ~0x400;
        }
        if (a->op[3] == 1) {
            p->flags |= 0x800;
        } else if (a->op[3] == 2) {
            p->flags &= ~0x800;
        }
        if (a->op[4] == 1) {
            *(u16 *)(p->model + 0x32) &= ~2;
        } else if (a->op[4] == 2) {
            *(u16 *)(p->model + 0x32) |= 2;
        }
        if (a->op[5] == 1) {
            p->flags |= 0x80;
        } else if (a->op[5] == 2) {
            p->flags &= ~0x80;
        }
        break;
    }
}
