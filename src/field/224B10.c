#include "common.h"

extern u16 D_0023B1F8;
extern u16 D_0023B1FA;
extern f32 D_0023B200;
extern f32 D_0023B204;
extern f32 D_0023B208;
extern f32 D_0023B20C;
extern s32 D_0023B210;

void func_00224B10(u16 *arg0, u16 *arg1, void *arg2, void *arg3) {
    f32 temp_f_0;
    f32 temp_f_2;
    *arg0 = D_0023B1F8;
    *arg1 = D_0023B1FA;
    *((f32 *) (((u8 *) arg2) + 0)) = (f32) D_0023B200;
    temp_f_0 = D_0023B204;
    temp_f_2 = D_0023B208;
    *((f32 *) (((u8 *) arg2) + 0xC)) = (f32) D_0023B20C;
    *((f32 *) (((u8 *) arg2) + 8)) = (f32) temp_f_2;
    *((f32 *) (((u8 *) arg2) + 4)) = (f32) temp_f_0;
    *((f32 *) (((u8 *) arg3) + 0)) = (f32) (*((f32 *) (((u8 *) (&D_0023B210)) + 0)));
    *((f32 *) (((u8 *) arg3) + 4)) = (f32) (-(*((f32 *) (((u8 *) (&D_0023B210)) + 4))));
}
