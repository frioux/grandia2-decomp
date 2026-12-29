#include "common.h"

s32 *McOperationName(s32 arg0) {
    switch (arg0) {
    case 1:
        return STR_00244960;
    case 2:
        return STR_00244970;
    case 3:
        return STR_00244980;
    case 7:
        return STR_00244990;
    case 11:
        return STR_002449A0;
    case 12:
        return STR_002449B0;
    default:
        return STR_002449C0;
    }
}
