#include "common.h"
#include "slots.h"

extern s32 FieldSoftResetRequested(void);
extern void FieldSoftReset(void);

s32 FieldGdFsRead(s32 a, s32 b, s32 c) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
    }
    result = gdFsRead(a, b, c);
    if (result != 0) {
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
        return result;
    }
    return 0;
}
