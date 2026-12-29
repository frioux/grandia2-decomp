#include "common.h"
#include "slots.h"

extern s32 TitleSoftResetRequested(void);
extern void TitleSoftReset(void);

s32 TitleGdFsRead(s32 a, s32 b, s32 c) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
    }
    result = gdFsRead(a, b, c);
    if (result != 0) {
        if (TitleSoftResetRequested() == 1) {
            TitleSoftReset();
        }
        return result;
    }
    return 0;
}
