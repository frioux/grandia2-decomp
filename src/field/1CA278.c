#include "common.h"

unsigned long long LightGetDirectionParty(void *arg0, void *arg1) {
    *((f32 *) (((u8 *) arg1) + 0)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x10)));
    arg1 = ((u8 *) arg1) + 0x4;
    *((f32 *) arg1) = (f32) (*((f32 *) (((u8 *) arg0) + 0x14)));
    *((f32 *) (((u8 *) (arg1 + 0x2)) + 0x2)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x18)));
}
