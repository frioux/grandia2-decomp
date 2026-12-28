#include "common.h"

extern s32 McEventCallback;
extern s32 McProgressCallback;

void McCallbacksInit(void) {
    (*(s32 (**)(s32 *))0x10028C)(&McEventCallback);
    (*(s32 (**)(s32 *))0x100298)(&McProgressCallback);
}
