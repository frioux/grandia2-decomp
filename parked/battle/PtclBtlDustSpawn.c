#include "common.h"
#include "battle.h"
#include "slots.h"

/* Parked: score 1980. Registers of the slot, the block and the float constants. */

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

extern void *D_16E958_[] asm("ptclBtlDustGroups");
extern Spark0012C2D8 *PtclBtlDustAlloc(void);
extern s32 PtclBtlDustGroupFindFree(void);
extern void *func_0010F410(s32);

#define RandF() ((f32) syRand() * 0.000030517578125f)

void PtclBtlDustSpawn(s32 type, Source0012C2D8 *source, f32 x, f32 z) {
    Spark0012C2D8 *spark;
    Burst0012C2D8 *burst;
    Fork0012C2D8 *fork;
    s32 slot;
    s32 i;

    switch (type) {
    case 1:
        spark = PtclBtlDustAlloc();
        if (spark != NULL) {
            spark->kind = type;
            spark->age = 0;
            spark->scale = 1.0f;
            spark->life = 40.0f;
            spark->pos.x = x + (RandF() - 0.5f) * 20.0f;
            spark->pos.y = 40.0f;
            spark->pos.z = z + (RandF() - 0.5f) * 20.0f;
            spark->unk1C = 0;
        }
        break;
    case 2:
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
    case 0x80:
        slot = PtclBtlDustGroupFindFree();
        if (slot < 32) {
            burst = func_0010F410(sizeof(Burst0012C2D8));
            burst->kind = type;
            burst->age = 0;
            D_16E958_[slot] = burst;
            burst->pos.x = x + (RandF() - 0.5f) * 20.0f;
            burst->pos.y = 40.0f;
            burst->pos.z = z + (RandF() - 0.5f) * 20.0f;
            for (i = 0; i < 8; i++) {
                spark = PtclBtlDustAlloc();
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
                burst->vx[i] = njSin((s32) (RandF() * 65536.0f)) * 128.0f;
                burst->vz[i] = njCos((s32) (RandF() * 65536.0f)) * 128.0f;
            }
        }
        break;
    case 0x81:
        {
            s32 slot;
            s32 i;

        slot = PtclBtlDustGroupFindFree();
        if (slot < 32) {
            D_16E958_[slot] = fork = func_0010F410(sizeof(Fork0012C2D8));
            fork->kind = type;
            fork->age = 0;
            fork->pos.x = x + njSin(source->yaw) * 50.0f + (RandF() - 0.5f) * 20.0f;
            fork->pos.y = 40.0f;
            fork->pos.z = z + njCos(source->yaw) * 50.0f + (RandF() - 0.5f) * 20.0f;
            fork->vx[0] = njSin(source->yaw - 0x6000) * 128.0f;
            fork->vz[0] = njCos(source->yaw - 0x6000) * 128.0f;
            fork->vx[1] = njSin(source->yaw + 0x6000) * 128.0f;
            fork->vz[1] = njCos(source->yaw + 0x6000) * 128.0f;
            for (i = 0; i < 4; i++) {
                spark = fork->sparks[i] = PtclBtlDustAlloc();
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
                spark->unk1C = 0;
                spark->kind = 0;
                spark->pos = fork->pos;
            }
        }
        }
        break;
    }
}
