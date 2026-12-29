#include "common.h"

typedef struct {
    u8 pad0[0x30];
    void *unk30;
    void *unk34;
} S216C30_var_s0;

s32 ChrModelCountParts(void *arg0) {
    s32 var_s1;
    void *temp_a0;
    S216C30_var_s0 *var_s0;

    var_s1 = 0;
    var_s0 = arg0;
    if (var_s0 == 0) {
        return 0;
    }
    do {
        temp_a0 = var_s0->unk30;
        if (temp_a0 != 0) {
            var_s1 += ChrModelCountParts(temp_a0);
        }
        var_s0 = var_s0->unk34;
        var_s1 += 1;
    } while (var_s0 != 0);
    return var_s1;
}
