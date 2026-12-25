/* Parked: score 440. Camera fly-in shot; the unit array is addressed from another base register. */
#include "common.h"
#include "battle.h"

extern Vec3f *UnitPartPosition(s32, s32);
extern void CameraStart(s32, s32, s32, s32);

/* A camera shot that drops in front of the unit at index 4 and backs off. */
void func_00147BB0(BattleCamera *camera, CameraShot *shot) {
    switch (shot->step) {
    case 0: {
        Vec3f *at;
        s32 facing;

        camera->distance = 250.0f;
        at = UnitPartPosition(4, 1);
        camera->x = at->x;
        camera->pitch = 0x3E00;
        camera->y = at->y + *(f32 *)((u8 *)D_00161B18 + 4 * 0x254 + 0x70) * 0.2f;
        camera->z = at->z;
        facing = *(s32 *)((u8 *)D_00161B18 + 4 * 0x254 + 0xA8);
        if (((facing + 0x8000) & 0xFFFF) > 0x8000) {
            camera->yaw = (facing + 0x7800) & 0xFFFF;
        } else {
            camera->yaw = (facing - 0x7800) & 0xFFFF;
        }
        camera->roll = 0;
        shot->timer = 0;
        shot->step++;
    }
    case 1:
        camera->distance += 7.8125f;
        if (shot->timer >= 0x60) {
            camera->pitch = (s32)((*(f32 (**)(s32))0x100598)((shot->timer - 0x60) << 9) * 3584.0f + 12288.0f);
        }
        if (++shot->timer >= 0x80) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}
