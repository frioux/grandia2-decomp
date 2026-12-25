#include "common.h"
#include "battle.h"

extern s32 D_00161B98;

void func_00127A20(BattleCamera *camera) {
    camera->pitch = 0x2800;
    camera->distance = 1500.0f;
    camera->yaw = 0x8000;
    camera->x = 0;
    camera->y = 0;
    camera->z = 0;
    camera->roll = 0;
}

void func_00127A58(void *arg0, void *arg1) {
    void *temp_s0;
    void *temp_s1;
    f32 *temp_new;
    if ((*((s32 *) (((u8 *) arg1) + 8))) == 0) {
        *((f32 *) (((u8 *) arg0) + 0x38)) = 100.0f;
        *((s32 *) (((u8 *) arg1) + 8)) = (s32) ((*((s32 *) (((u8 *) (*((void **) (((u8 *) arg1) + 0xC)))) + 0x58))) + 0x100);
        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
    }
    temp_s1 = (*((void **) (((u8 *) arg1) + 0xC))) + 0x80;
    temp_s0 = (s32 *) ((((*((s32 *) (((u8 *) arg1) + 8))) & 0xF) * 0x254) + ((u8 *) (&D_00161B98)));
    temp_new = (f32 *) (((u8 *) (*((void **) (((u8 *) arg1) + 0xC)))) + 0x80);
    *((f32 *) (((u8 *) arg0) + 0x58)) = (f32) (((*((f32 (**)(void *, void *)) 0x1005C4))(temp_s1, temp_s0) * 0.3f) + 512.0f);
    *((f32 *) (((u8 *) arg0) + 0x34)) = (f32) (((*((f32 *) (((u8 *) temp_s0) + 0))) + (*temp_new)) * 0.5f);
    *((f32 *) (((u8 *) arg0) + 0x3C)) = (f32) (((*((f32 *) (((u8 *) temp_s0) + 8))) + (*((f32 *) (((u8 *) temp_s1) + 8)))) * 0.5f);
}

extern BattleUnit D_001634B4[]; /* D_00161B18[11] */
extern f32 func_00118688(u32);

/* Frames every unit in the fight. */
void func_00127B48(BattleCamera *camera, CameraShot *shot) {
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
    f32 height;
    f32 far;
    f32 h;
    f32 d;
    BattleUnit *unit;
    u32 bit;
    u32 mask;
    BattleUnit *other;

    if (shot->step == 0) {
        min_x = 99999.9f;
        min_z = 99999.9f;
        max_x = -99999.9f;
        max_z = -99999.9f;
        height = 0.0f;
        for (unit = D_001634B4, bit = 0x800; bit != 0; unit--, bit >>= 1) {
            if (D_00164EC8 & bit) {
                if (unit->position[0] < min_x) {
                    min_x = unit->position[0];
                }
                if (max_x < unit->position[0]) {
                    max_x = unit->position[0];
                }
                if (unit->position[2] < min_z) {
                    min_z = unit->position[2];
                }
                if (max_z < unit->position[2]) {
                    max_z = unit->position[2];
                }
                h = func_00118688(unit->id);
                if (height < h) {
                    height = h;
                }
            }
        }
        if (shot->actor->state == 0x81) {
            f32 *position = shot->actor->position;

            if (position[0] < min_x) {
                min_x = position[0];
            }
            if (max_x < position[0]) {
                max_x = position[0];
            }
            if (position[2] < min_z) {
                min_z = position[2];
            }
            if (max_z < position[2]) {
                max_z = position[2];
            }
        }
        camera->y = height * 0.5f;
        camera->x = (min_x + max_x) * 0.5f;
        camera->z = (min_z + max_z) * 0.5f;
        far = 0.0f;
        
        for (other = D_001634B4, mask = 0x800; mask != 0; other--, mask >>= 1) {
            if (D_00164EC8 & mask) {
                f32 dx = other->position[0] - camera->x;
                f32 dz = other->position[2] - camera->z;

                d = (*(f32 (**)(f32))0x100A4C)(dx * dx + dz * dz);
                if (far < d) {
                    far = d;
                }
            }
        }
        if (shot->actor->state == 0x81) {
            f32 dx = shot->actor->position[0] - camera->x;
            f32 dz = shot->actor->position[2] - camera->z;

            d = (*(f32 (**)(f32))0x100A4C)(dx * dx + dz * dz);
            if (far < d) {
                far = d;
            }
        }
        camera->distance = far + 512.0f;
        if (shot->actor->state != 0x81) {
            camera->pitch = 0x3400;
            camera->yaw = 0x8000;
            camera->roll = 0;
        }
        shot->step++;
    }
}
