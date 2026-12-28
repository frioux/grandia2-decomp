#include "common.h"

typedef struct Node12BA08 Node12BA08;

struct Node12BA08 {
    u8 pad0[0x2C];
    Node12BA08 *child;
    Node12BA08 *sibling;
};

typedef struct {
    s32 flags;
    Node12BA08 *model;          /* +0x4 */
    Node12BA08 *root;           /* +0x8 */
    u8 motionA[8];              /* +0xC */
    u8 motionB[0xC];            /* +0x14 */
    void *data;                 /* +0x20 */
    s32 unk24;
    s32 indexA;                 /* +0x28 */
    s32 unk2C;
    s32 indexB;                 /* +0x30 */
} Stage12BA08;

extern Stage12BA08 D_0016D8E8;
extern u32 D_00108040;
extern s32 D_00165D48;
extern u8 D_0016548D;
extern char D_00167BF8[];
extern void func_001224C8(void);
extern void func_0012B4E8(Node12BA08 *, void *);
extern void func_0012B570(Node12BA08 *, s32);
extern void func_0012B768(Node12BA08 *, s32);
extern void func_00129240(void);
extern void DrawViewSet(s32);

/* Draws the battle's stage. */
void func_0012BA08(void) {
    Stage12BA08 *stage = &D_0016D8E8;

    if (stage->flags & 1) {
        (*(s32 (**)(void))0x10087C)();
        (*(void (**)(s32, f32, f32, f32))0x100A74)(0, 0.0f, -5.0f, 0.0f);
        func_001224C8();
        (*(s32 (**)(void *))0x100A14)(stage->motionA);
        func_0012B4E8(stage->model->child, stage->data);
        (*(s32 (**)(void *))0x100A14)(stage->motionB);
        if (stage->root->child->sibling->child != NULL) {
            func_0012B570(stage->root->child->sibling->child, stage->indexB);
        }
        if (stage->root->child->child != NULL) {
            func_0012B768(stage->root->child->child, stage->indexA);
        }
        (*(void (**)(void))0x10080C)();
        if (D_00108040 & 0x80000) {
            func_00129240();
        }
        DrawViewSet(0);
        if (D_00165D48 > 0 && (D_0016548D & 0x40)) {
            (*(s32 (**)(s32, const char *, ...))0x100810)(0x1E0007, D_00167BF8, D_00165D48);
        }
    }
}

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct  {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct  {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct  {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit D_00161B18[];
extern u32 D_00164EC8;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;
struct BattleCamera {
    s32 time;
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;
    Vec3f from_offset;
    s32 from_pitch;
    s32 from_yaw;
    s32 from_roll;
    f32 from_distance;
    f32 x;
    f32 y;
    f32 z;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    Vec3f smooth_offset;
    u8 pad68[0xC];
    s32 smooth_pitch;
    s32 smooth_yaw;
    s32 unk7C;
    f32 smooth_distance;
};
struct CameraShot {
    s32 kind;
    s32 timer;
    s32 step;
    BattleUnit *actor;
    s32 unk10;
    Vec3f target;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    s32 fov;
    f32 unk40;
    s32 view;
    s32 view_unit;
};
extern CameraShot D_001656E8;
extern BattleCamera D_16D768;

typedef struct  {
    u8 bytes[8];
} Name12BB50;
typedef struct  {
    u8 pad0[0x20C];
    Name12BB50 *picture;
} Given12BB50;
extern s32 D_00161800;
extern s32 gSpecialBattle;
extern Given12BB50 *D_00161804;
extern s32 D_0016563C;
extern void *D_00161878;
extern Name12BB50 D_0016D938;
extern u8 D_0016D928[];
extern s32 ArchiveRead(s32, s32, void *);

void func_0012BB50(void) {
    s32 header[12];
    if ((D_00161800 != 0) && (gSpecialBattle < 101)) {
        if (D_00161804->picture != ((void *) 0)) {
            D_0016D938 = *D_00161804->picture;
            return;
        }
        *((s32 *) (&D_0016D938)) = 0;
    } else
        if (D_0016563C < 0x80) {
        *((s32 *) (&D_0016D938)) = 0;
    } else
        if (ArchiveRead(8, D_0016563C, D_00161878) != 0) {
        ((void (*)(s32 *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(header, D_00161878, 0, 0, 0);
        ((s32 (*)(u8 *, s32 *, s32, s32)) (*((s32 *) 0x100A20)))(D_0016D928, header, 0, 0x40000000);
        *((u8 **) (&D_0016D938)) = D_0016D928;
        ((s32 *) (&D_0016D938))[1] = 1;
        ((s32 (*)(Name12BB50 *)) (*((s32 *) 0x10077C)))(&D_0016D938);
    }
}
