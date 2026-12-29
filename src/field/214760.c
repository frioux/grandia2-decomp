#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} SFieldVecDot_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} SFieldVecDot_arg1;

f32 FieldVecDot(SFieldVecDot_arg0 *arg0, SFieldVecDot_arg1 *arg1) {
    return (arg0->unk0 * arg1->unk0) + (arg0->unk4 * arg1->unk4) + (arg0->unk8 * arg1->unk8) + (arg0->unkC * arg1->unkC);
}
