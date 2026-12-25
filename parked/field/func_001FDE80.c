/* float registers of y and z swapped; three more copies at 0x1F48D0, 0x20A608, 0x20F3B0. */
#include "common.h"

void func_001FDE80(void *arg0, void *arg1) {
    f32 x;
    f32 y;
    f32 z;
    f32 oldZ;

//P
    x = ((f32 *) arg1)[0];
    z = ((f32 *) arg1)[2];
    y = ((f32 *) arg1)[1];
    oldZ = ((f32 *) arg0)[4];
//E
//P
    ((f32 *) arg0)[4] = z;
    ((f32 *) arg0)[2] = x;
    ((f32 *) arg0)[18] = x - ((f32 *) arg0)[2];
    ((f32 *) arg0)[19] = y - ((f32 *) arg0)[3];
    ((f32 *) arg0)[20] = z - oldZ;
    ((f32 *) arg0)[3] = y;
//E
}
