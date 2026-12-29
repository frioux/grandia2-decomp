#include "common.h"

extern void BattleFree(void *);
extern s32 pointTrails;

void PointTrailFree(s32 arg0) {
    void **temp_s0;
    void *temp_v0;
    if (arg0 >= 0) {
        temp_s0 = (s32 *) ((arg0 * 4) + ((u8 *) (&pointTrails)));
        temp_v0 = *temp_s0;
        if (temp_v0 != 0) {
            BattleFree(*((void **) (((u8 *) temp_v0) + 0xC)));
            BattleFree(*temp_s0);
            *temp_s0 = 0;
        }
    }
}
