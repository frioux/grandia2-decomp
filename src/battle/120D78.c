#include "common.h"
#include "battle.h"

typedef struct {
    u8 *pieces;
    s32 type;
    u8 pad8[0x18];
} Spark120D78;

extern Spark120D78 D_16D4E8[];
extern u8 D_00161AC0[];
extern u8 D_00167750[];
extern u32 __fixunssfsi(f32);
extern void func_001191E8(f32 *, void *, f32, f32, f32, f32);

/* Draws the eight pieces of one spark. */
void SparkDraw(s32 group) {
    f32 colour[8];
    Spark120D78 *spark;
    s32 *kind;
    f32 *piece;
    s32 i;

    (*(void (**)(u8 *))0x100A14)(D_00161AC0);
    (*(void (**)(s32))0x100884)(1);
    (*(void (**)(s32, u32))0x1009F4)(0, 0);
    spark = &D_16D4E8[group];
    kind = &D_16D4E8[group].type;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    colour[2] = 0.0f;
    colour[3] = 0.0f;
    piece = (f32 *)(spark->pieces + 4);
    for (i = 7; i >= 0; i--) {
        s32 type = *kind + 7;

        (*(void (**)(s32, u32))0x1009F4)(type, (__fixunssfsi(piece[0] * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
        func_001191E8(colour, D_00167750, piece[2], piece[3], piece[4], 0.0f);
        piece += 8;
    }
    (*(void (**)(void))0x100880)();
}

typedef struct {
    f32 life;
    f32 x, y, z;            /* +0x4 */
    f32 vx, vy, vz;         /* +0x10 */
    s32 turn[3];            /* +0x1C */
    s32 spin[3];            /* +0x28 */
} Shard00120EC8;

typedef struct {
    s32 state;
    Shard00120EC8 shards[12];
} Burst00120EC8;

typedef struct {
    void *data;
    s32 unk4;
    f32 x, y, z;            /* +0x8 */
    u8 pad14[8];
    void (*update)(s32);    /* +0x1C */
} Slot001207F8;

extern Slot001207F8 D_0016D4E8[];
extern void BattleFree(void *);

#define RANDOM ((f32)((s32 (*)(void)) *(s32 *)0x101970)() * (1.0f / 32768.0f))

/* Throws out and moves the shards of one burst, freeing it when all are gone. */
void func_00120EC8(s32 slot) {
    Burst00120EC8 *burst = D_0016D4E8[slot].data;
    Shard00120EC8 *shard;
    Shard00120EC8 *other;
    s32 i;
    s32 j;

    switch (burst->state) {
    case 0:
        for (i = 0, shard = burst->shards; i < 12; i++, shard++) {
            shard->x = D_0016D4E8[slot].x;
            shard->y = D_0016D4E8[slot].y;
            shard->z = D_0016D4E8[slot].z;
            shard->vx = (RANDOM - 0.5f) * 8.0f;
            shard->vy = RANDOM * 16.0f;
            shard->vz = (RANDOM - 0.5f) * 8.0f;
            shard->turn[0] = shard->turn[1] = shard->turn[2] = 0;
            shard->spin[0] = (RANDOM - 0.5f) * 16384.0f;
            shard->spin[1] = (RANDOM - 0.5f) * 16384.0f;
            shard->spin[2] = (RANDOM - 0.5f) * 16384.0f;
            shard->life = 1.0f;
        }
        burst->state++;
    case 1:
        for (j = 0, other = burst->shards; j < 12; j++, other++) {
            if (other->life < 1.0f) {
                other->life -= 0.015f;
                if (other->life < 0.0f) {
                    other->life = 0.0f;
                    continue;
                }
            }
            other->vy -= 0.5f;
            other->y += other->vy;
            other->x += other->vx;
            other->z += other->vz;
            other->turn[0] += other->spin[0];
            other->turn[1] += other->spin[1];
            other->turn[2] += other->spin[2];
            if (other->y < 0.0f) {
                other->y = -other->y;
                other->vy *= -0.75f;
                if (other->life >= 1.0f) {
                    other->life = 0.985f;
                }
            }
        }
        for (j = 0, other = burst->shards; j < 12; j++, other++) {
            if (other->life > 0.0f) {
                break;
            }
        }
        if (j == 12) {
            BattleFree(D_0016D4E8[slot].data);
            D_0016D4E8[slot].data = NULL;
        }
        break;
    }
}
