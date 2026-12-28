/* score 30 */
#include "common.h"

typedef f32 FVECTOR[4] __attribute__((aligned(16)));
typedef s32 IVECTOR[4] __attribute__((aligned(16)));
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct GphMotion {
    s32 unk0;
    u16 frameCount;
    u8 pad6[2];
    u16 flags;
    u16 unkA;
    u16 partCount;
    u16 playFlags;
} GphMotion;

typedef struct GphMotSlot {
    GphMotion *motion;
    f32 frame;
} GphMotSlot;

typedef struct GphGaObject {
    u8 mode;
    u8 flags;
    u8 clip;
    u8 unk3;
    u8 pad4[4];
    s32 texId;
    u8 *vtxPkt;
    FVECTOR center;
    f32 radius;
    void *deformBuf0;
    f32 unk28;
    void *deformBuf1;
    f32 unk30;
    void *envUv;
    f32 *ambient;
    s32 lightBlock;
    s32 unk40;
    s32 triCount;
    s32 vtxCount;
    u16 *skin;
    void *indices;
    s32 gsPkt;
    s32 mtx;
    void *mtx2;
    FVECTOR *verts;
    void *normals;
    void *uvs;
    void *colors;
    f32 unk70;
    f32 unk74;
    f32 uOffset;
    f32 vOffset;
} GphGaObject;

typedef struct GphPart {
    s32 unk0;
    s32 id;
    u16 flags;
    u8 unkA;
    u8 motionSlot;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    GphGaObject *gaObjs;
    GphGaObject *gaObjsCopy;
    u16 child;
    u16 next;
    u16 groupPartCount;
    u8 pad4E[2];
    u8 drawFlags;
    u8 drawn;
    u16 unk52;
    u16 attr;
    u16 gsFlags;
    u8 alphaFix;
    u8 unk59;
    u8 unk5A;
    u8 prio;
    u8 effect;
    u8 pad5D;
    u16 gaObjCount;
    s16 uvScroll[4];
    s32 gsPkt;
    void *skinBuf;
    FVECTOR color;
    FVECTOR ambient;
    FVECTOR cullSphere;
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 objId;
    u16 flags;
    s8 cull;
    u8 unkB;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    u16 partCount;
    u8 pad42[2];
    GphPart *parts;
    f32 *restMtx;
    FMATRIX *viewMtx;
    f32 cullScale;
    u32 pktSize;
    GphGaObject *gaObjs;
    u16 gaObjCount;
    u8 pad5E[2];
    FVECTOR cullSphere;
    s32 motionMode;
    f32 blend;
    u8 pad78[8];
    GphMotSlot motion[2];
} GphModel;

typedef struct ChrFaceAnim {
    u8 face;
    u8 mode;
    u16 blinkStep;
    u16 blinkTimer;
    u16 stepTimer;
    s32 *faces;
} ChrFaceAnim;

struct GphModel;

struct GphMotion;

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

typedef struct FldMoveCmdMove {
    f32 pos[3];
    u8 padC[4];
    f32 speed;
    f32 speed2;
} FldMoveCmdMove;

typedef struct FldMoveCmdK4 {
    s32 a;
    s32 b;
    f32 c;
    f32 d;
    s16 e;
} FldMoveCmdK4;

typedef struct FldMoveCmd {
    s16 id;
    s8 kind;
    s8 type;
    s8 state;
    u8 flags;
    s16 unk6;
    u8 pad8[8];
    union {
        FldMoveCmdMove move;
        struct {
            s32 a;
            s32 b;
            s16 c;
            s16 d;
        } i;
        struct {
            s32 a;
            f32 b;
            s16 c;
            s16 d;
        } f;
        FldMoveCmdK4 k4;
    } u;
    u8 pad28[8];
    struct FldMoveCmd *next;
    u8 pad34[0xC];
} FldMoveCmd;
struct ChrFaceAnim;
struct GphGaObject;
struct GphModel;
struct GphMotion;
struct GphPart;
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
struct GphModel;
struct GphPart;
void func_001F69B0(void *);
void func_001CED90(struct ChrObj *, struct FldMoveCmd *);
void func_001CED90(ChrObj *o, FldMoveCmd *n) {
    FldMoveCmd *cur;
    FldMoveCmd *prev;

    if (o->moveCmds == n) {
        o->moveCmds = n->next;
        func_001F69B0(n);
        return;
    }
    prev = ((void *)0);
    cur = o->moveCmds;
    goto loop;
found:
    prev->next = cur->next;
    ((s32 (*)(FldMoveCmd *))func_001F69B0)(cur);
    return;
loop:
    if (cur == ((void *)0)) return;
    if (cur == n) goto found;
    prev = cur;
    cur = cur->next;
    goto loop;
}
