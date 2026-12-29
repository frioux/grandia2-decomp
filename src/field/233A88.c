#include "common.h"
#include "slots.h"

extern s32 gTexMapIdCount;
extern void FieldTexListInit(volatile unsigned long long);
extern void TexEntryClear(void *);
extern s32 gTexMapIds;

void TexMapIdAdd(s32 arg0) {
    *(s32 *)((u8 *)(&(&gTexMapIdCount)[gTexMapIdCount]) + 4) = arg0;
    gTexMapIdCount += 1;
}

typedef struct {
    s32 unk0;
    u8 pad4[0x3C];
    u16 unk40;
} S233AB0_temp_s0;

void TexMapIdsRelease(void) {
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    S233AB0_temp_s0 *temp_s0;
    temp_s4 = *(*((s32 **) 0x1020C0));
    var_a0 = 0;
    temp_s6 = *(*((s32 **) 0x1020BC));
    temp_s5 = gTexMapIdCount;
    if (temp_s5 > 0) {
        var_v0 = 0 * 4;
        do {
            var_v0 = var_a0 * 4;
            var_s1 = 0;
            temp_s3 = *((s32 *) (var_v0 + ((u8 *) (&gTexMapIds))));
            if (temp_s4 > 0) {
                do {
                    var_v0_2 = var_s1 * 0x44;
                    temp_s0 = var_v0_2 + temp_s6;
                    if (((temp_s0->unk0) == temp_s3) && ((temp_s0->unk40) == 0)) {
                        njReleaseTextureNum(temp_s0);
                        TexEntryClear(temp_s0);
                    }
                    var_s1 += 1;
                }
                while (var_s1 < temp_s4);
                var_s2 = var_a0 + 1;
                var_v0_2 = 0 * 0x44;
            } else {
            }
            var_s2 = var_a0 + 1;
            var_a0 = var_s2;
        }
        while (var_a0 < temp_s5);
    }
    gTexMapIdCount = 0;
    FieldTexListInit(var_a0);
}

typedef struct  {
    s32 count;
    s32 ids[1];
} S23BAD0;

s32 TexMapIdRemove(s32 arg0) {
    int new_var; /* matching quirk */
    s32 i;
    new_var = ((S23BAD0 *) &gTexMapIdCount)->count;
    for (i = 0; i < new_var; i++) {
        if (((S23BAD0 *) &gTexMapIdCount)->ids[i] == arg0) {
            ((S23BAD0 *) &gTexMapIdCount)->ids[i] = 0;
            return 0;
        }
    }
    return 0;
}
