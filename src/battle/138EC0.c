#include "common.h"

extern void *BattleAlloc(s32);
extern void BattleFree(void *);
extern s32 btlHudMissMarkers;

void BtlHudMissMarkerSet(void *arg0, s32 arg1) {
    void *temp_v0;
    void *var_a0;
    var_a0 = *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&btlHudMissMarkers))));
    if (arg1 == 0) {
        if (var_a0 != 0) {
            BattleFree(var_a0);
            *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&btlHudMissMarkers)))) = 0;
        }
    } else {
        if (var_a0 == 0) {
            temp_v0 = BattleAlloc(0x10);
            *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&btlHudMissMarkers)))) = temp_v0;
            var_a0 = temp_v0;
        }
        *((s32 *) (((u8 *) var_a0) + 0)) = 0;
        *((f32 *) (((u8 *) var_a0) + 8)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x80)));
        *((s32 *) (((u8 *) var_a0) + 4)) = 0;
        *((f32 *) (((u8 *) var_a0) + 0xC)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
    }
}
