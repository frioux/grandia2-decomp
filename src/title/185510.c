#include "common.h"

s8 *func_00185510(s8 *arg0) {
    s8 *var_a0;

    var_a0 = arg0;
    if (*var_a0 != 0xA) {
        do {
            var_a0 += 1;
        } while (*var_a0 != 0xA);
    }
    return var_a0;
}
