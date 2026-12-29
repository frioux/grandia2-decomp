/* Parked: score 360. The chunk's type is masked from the word read by the loop's test; here it is read again with lhu. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 **data;
} Model0010D470;

void ModelCalcBounds(Model0010D470 *model, f32 *min, f32 *max) {
    s32 *cmd;
    u16 op;
    s32 count;
    f32 *v;
    min[0] = (min[1] = (min[2] = 99999.0f));
    max[0] = (max[1] = (max[2] = -99999.0f));
    cmd = *model->data;
    if (cmd != NULL) {
        while ((*cmd & 0xFFFF) != 0xFF) {
            op = *cmd & 0xFFFF;
            switch (op) {
                case 0x29:
                case 0x2A:
                    count = *((s16 *) (((u8 *) cmd) + 6));
                    v = (f32 *) (cmd + 2);
                    while (count > 0) {
                    if ((*v) < min[0]) {
                        min[0] = *v;
                    }
                    if (max[0] < (*v)) {
                        max[0] = *v;
                    }
                    v++;
                    if ((*v) < min[1]) {
                        min[1] = *v;
                    }
                    if (max[1] < (*v)) {
                        max[1] = *v;
                    }
                    v++;
                    if ((*v) < min[2]) {
                        min[2] = *v;
                    }
                    if (max[2] < (*v)) {
                        max[2] = *v;
                    }
                    v += 4;
                    if (op == 0x2A) {
                        v++;
                    }
                    count--;
                }
                    break;
            }
            cmd += (*cmd >> 16) + 1;
        }
    }
}
