#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Request;

void MovieInitLibrary(void) {
    Request request;

    memset(&request, 0, sizeof(request));
    request.unk0 = 0x38;
    request.unk4 = 5;
    request.unk8 = 2;
    request.unkC = 2;
    ((s32 (*)(Request *))*(s32 *)func_00256A20_2Slot)(&request);
}
