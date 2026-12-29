#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S226878_arg0;

f32 func_00226878(S226878_arg0 *arg0, S226878_arg0 *arg1) {
    return (arg0->unk0 * arg1->unk0) + (arg0->unk4 * arg1->unk4) + (arg0->unk8 * arg1->unk8);
}
