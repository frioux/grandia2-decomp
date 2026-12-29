#include "common.h"

void LightGetPositionTenant(void *arg0, void *arg1) {
    if (arg1) {
        *((f32 *) (((u8 *) arg1) + 0)) = (f32) (*((f32 *) (((u8 *) arg0) + 4)));
    } else {
        *((f32 *) (((u8 *) arg1) + 0)) = (f32) (*((f32 *) (((u8 *) arg0) + 4)));
    }
    arg1 = (u8 *) (arg1 + 4);
    do {
        *((f32 *) (((u8 *) arg1) + 0x0)) = (f32) (*((f32 *) (((u8 *) arg0) + 8)));
        *((f32 *) (arg1 + 4)) = (f32) (*((f32 *) (((u8 *) arg0) + 0xC)));
    }
    while (0);
}
