#include "common.h"

s32 *CardOperationName(s32 arg0) {
    switch (arg0) {
    case 1:
        return STR_0018CCB0;
    case 2:
        return STR_0018CCC0;
    case 3:
        return STR_0018CCD0;
    case 7:
        return STR_0018CCE0;
    case 11:
        return STR_0018CCF0;
    case 12:
        return STR_0018CD00;
    default:
        return STR_0018CD10;
    }
}
