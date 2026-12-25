/* permuter best, score 255 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    s32 unk0;
    s16 *plist;
} Model;

s32 func_00268280(Model *model) {
    s16 *p = model->plist;
    u16 head;
    s32 type;
    if ((unsigned char) (p != 0)) {
        for (; (type = (s16) (*p)) != 0xFF; head = *p) {
            type = head & 0xFF;
            if (type < 8) {
                p += 1;
            } else
                if (type < 16) {
                p += 2;
            } else {
                p++;
                if ((type >= 64) && (head & 0x8000)) {
                    return 1;
                }
                p += (*p) + 1;
            }
        }
    }
    return 0;
}
