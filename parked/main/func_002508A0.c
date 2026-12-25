/* 780 or so: the disc ends the three tests on b without conditional moves. */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} S;
extern S D_002AF450;

s32 func_002508A0(void) {
    if (D_002AF450.a != 8 && D_002AF450.b != 8) {
        if (D_002AF450.a == 0 && D_002AF450.b == 0) {
            return 0;
        }
        if (D_002AF450.a == 1) {
            if (D_002AF450.b != 2) {
                return 1;
            }
            return 3;
        }
        if (D_002AF450.b == 2) {
            return 2;
        }
    }
    return 8;
}
