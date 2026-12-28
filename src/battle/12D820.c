#include "common.h"

typedef struct {
    f32 size;
    f32 x, y, z;
    f32 rise;               /* +0x10 */
} Mote0012D820;

typedef struct {
    s32 unk0;
    s32 next;               /* +0x4 */
    f32 wait;               /* +0x8 */
    Mote0012D820 *mote;     /* +0xC */
} Cloud0012D820;

typedef struct {
    s32 id;
    u8 pad4[0x6C];
    f32 radius;             /* +0x70 */
    u8 pad74[0xC];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x34];
    s32 charge;             /* +0xC0 */
    u8 padC4[4];
    f32 level;              /* +0xC8 */
} Unit0012D820;

extern Cloud0012D820 D_0016E9D8[];
extern s32 D_00165640;
extern void BattleFree(void *);

/* Ages the motes around a charged unit and starts new ones. */
void func_0012D820(Unit0012D820 *unit) {
    Cloud0012D820 *cloud = &D_0016E9D8[unit->id];
    Mote0012D820 *mote;
    s32 i;
    s32 j;
    Mote0012D820 *other;

    if (cloud->next < 0x20) {
        if (unit->level * 12.0f + 4.0f <= cloud->wait) {
            f32 reach;
            s32 angle;

            mote = &cloud->mote[cloud->next];
            reach = unit->radius * ((*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f));
            angle = (s32)((*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f) * 65536.0f);
            mote->size = (*(s32 (**)(void))0x101970)() * (1.0f / 32768.0f) * 0.5f + 0.5f;
            mote->x = unit->x + (*(f32 (**)(s32))0x100A44)(angle) * reach;
            mote->y = unit->y;
            mote->z = unit->z + (*(f32 (**)(s32))0x100598)(angle) * reach;
            mote->rise = 0.0f;
            if (++cloud->next >= 0x20) {
                cloud->next = 0;
            }
            cloud->wait = 0.0f;
        }
        if (unit->charge < 2 || unit->level == 0.0f || D_00165640 != 0x80) {
            cloud->wait = 0.0f;
            cloud->next = 0x20;
        }
    } else if (cloud->wait > 128.0f) {
        BattleFree(cloud->mote);
        cloud->mote = NULL;
        cloud->unk0 = 0;
        return;
    }
    other = cloud->mote;
    for (j = 31; j >= 0; j--, other++) {
        if (other->size < 0.0f) {
            continue;
        }
        other->rise += 2.5f;
        if (other->rise > 320.0f) {
            other->size = 0.0f;
        }
    }
    cloud->wait += 1.0f;
}
