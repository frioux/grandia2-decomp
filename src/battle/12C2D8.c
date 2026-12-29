#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    f32 scale;                  /* +0x0 */
    f32 life;                   /* +0x4 */
    s32 kind;                   /* +0x8 */
    s32 age;                    /* +0xC */
    Vec3f pos;                  /* +0x10 */
    s32 unk1C;
} Spark0012C2D8;

typedef struct {
    s32 kind;                   /* +0x0 */
    s32 age;
    Vec3f pos;                  /* +0x8 */
    f32 vx[8];                  /* +0x14 */
    f32 vz[8];                  /* +0x34 */
    Spark0012C2D8 *sparks[8];   /* +0x54 */
} Burst0012C2D8;

typedef struct {
    s32 kind;                   /* +0x0 */
    s32 age;
    Vec3f pos;                  /* +0x8 */
    f32 vx[2];                  /* +0x14 */
    f32 vz[2];                  /* +0x1C */
    Spark0012C2D8 *sparks[4];   /* +0x24 */
} Fork0012C2D8;

typedef struct {
    u8 pad0[0xA8];
    s32 yaw;                    /* +0xA8 */
} Source0012C2D8;

extern void *ptclBtlDustGroups[];
extern Spark0012C2D8 *PtclBtlDustAlloc(void);
extern s32 PtclBtlDustGroupFindFree(void);
extern void *BattleAlloc(s32);

#define SIN ((f32 (*)(s32))*(s32 *)njSinSlot)
#define COS ((f32 (*)(s32))*(s32 *)njCosSlot)
#define RandF() ((f32) ((s32 (*)(void))*(s32 *)syRandSlot)() * 0.000030517578125f)

/* Throws up dust at a place: one puff (1 or 2), a burst of eight (0x80), or two trails behind the source (0x81). */
void PtclBtlDustSpawn(s32 type, Source0012C2D8 *source, f32 x, f32 z) {
    switch (type) {
    case 1: {
        Spark0012C2D8 *spark;

        spark = PtclBtlDustAlloc();
        if (spark != NULL) {
            spark->kind = type;
            spark->scale = 1.0f;
            spark->life = 40.0f;
            spark->age = 0;
            spark->pos.x = x + (RandF() - 0.5f) * 20.0f;
            spark->pos.y = 40.0f;
            spark->pos.z = z + (RandF() - 0.5f) * 20.0f;
            spark->unk1C = 0;
        }
        break;
    }
    case 2: {
        Spark0012C2D8 *spark;

        spark = PtclBtlDustAlloc();
        if (spark != NULL) {
            spark->kind = type;
            spark->age = 0;
            spark->scale = 1.0f;
            spark->life = 100.0f;
            spark->pos.x = x + (RandF() - 0.5f) * 20.0f;
            spark->pos.y = 80.0f;
            spark->pos.z = z + (RandF() - 0.5f) * 20.0f;
            spark->unk1C = 0;
        }
        break;
    }
    case 0x80: {
        Burst0012C2D8 *burst;
        s32 slot;
        s32 i;

        slot = PtclBtlDustGroupFindFree();
        if (slot < 32) {
            ptclBtlDustGroups[slot] = burst = BattleAlloc(sizeof(Burst0012C2D8));
            burst->kind = type;
            burst->age = 0;
            burst->pos.x = x + (RandF() - 0.5f) * 20.0f;
            burst->pos.y = 40.0f;
            burst->pos.z = z + (RandF() - 0.5f) * 20.0f;
            for (i = 0; i < 8; i++) {
                Spark0012C2D8 *spark = PtclBtlDustAlloc();

                burst->sparks[i] = spark;
                if (spark == NULL) {
                    for (; i < 8; i++) {
                        burst->sparks[i] = NULL;
                    }
                    break;
                }
                spark->kind = 0;
                spark->unk1C = 0;
                spark->scale = 1.0f;
                spark->life = 40.0f;
                spark->pos = burst->pos;
                burst->vx[i] = SIN((s32) (RandF() * 65536.0f)) * 128.0f;
                burst->vz[i] = COS((s32) (RandF() * 65536.0f)) * 128.0f;
            }
        }
        break;
    }
    case 0x81: {
        Fork0012C2D8 *fork;
        s32 slot;
        s32 i;

        slot = PtclBtlDustGroupFindFree();
        if (slot < 32) {
            ptclBtlDustGroups[slot] = fork = BattleAlloc(sizeof(Fork0012C2D8));
            fork->kind = type;
            fork->age = 0;
            fork->pos.x = x + SIN(source->yaw) * 50.0f + (RandF() - 0.5f) * 20.0f;
            fork->pos.y = 40.0f;
            fork->pos.z = z + COS(source->yaw) * 50.0f + (RandF() - 0.5f) * 20.0f;
            fork->vx[0] = SIN(source->yaw - 0x6000) * 128.0f;
            fork->vz[0] = COS(source->yaw - 0x6000) * 128.0f;
            fork->vx[1] = SIN(source->yaw + 0x6000) * 128.0f;
            fork->vz[1] = COS(source->yaw + 0x6000) * 128.0f;
            for (i = 0; i < 4; i++) {
                Spark0012C2D8 *spark = fork->sparks[i] = PtclBtlDustAlloc();

                if (spark == NULL) {
                    for (; i < 4; i++) {
                        fork->sparks[i] = NULL;
                    }
                    break;
                }
                spark->scale = 1.0f;
                if (i & 1) {
                    spark->life = 60.0f;
                } else {
                    spark->life = 40.0f;
                }
                spark->kind = 0;
                spark->unk1C = 0;
                spark->pos = fork->pos;
            }
        }
        break;
    }
    }
}
