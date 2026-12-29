#include "common.h"

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
} S21AE70_temp_a0;

s16 func_0021AE70(void **arg0) {
    S21AE70_temp_a0 *temp_a0;

    if ((arg0 == 0) || (temp_a0 = *arg0, (temp_a0 == 0))) {
        return 0;
    }
    return temp_a0->unk6;
}
