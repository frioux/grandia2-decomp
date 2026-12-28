#include "common.h"
#include "slots.h"
/* parked, score 60: the disc copies the third argument into a2 before it rounds the size */

s32 func_00190FB0(char *name, s32 mode, void *to) {
    s32 info[4];
    s32 file;
    s32 failed;
    s32 result;

    file = (*(s32 (**)(char *, s32))func_00255330Slot)(name, mode);
    result = -1;
    if (file != 0) {
        (*(s32 (**)(s32, s32 *))func_00254F70Slot)(file, info);
        do {
            info[0] = (info[0] + 0x7FF) >> 11;
        } while (0);
        failed = (*(s32 (**)(s32, s32, void *))func_00255538Slot)(file, info[0], to);
        (*(s32 (**)(s32))func_00254D90Slot)(file);
        result = failed ? -2 : 0;
    }
    return result;
}
