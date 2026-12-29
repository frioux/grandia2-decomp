// Parked: score 40. The request fields are stored in another order.
#include "common.h"
#include "slots.h"
#pragma nosched

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Request;

static inline void sendRequest(Request *request, s32 arg1, s32 arg0, s32 arg2) {
    request->unk4 = arg1;
    request->unk0 = arg0;
    request->unkC = arg2;
    request->unk8 = arg2;
    (*(s32 (**)(Request *))func_00256A20_2Slot)(request);
}

void MovieInitLibrary(void) {
    Request request;

    (*(s32 (**)(void *, s32, s32))memsetSlot)(&request, 0, 0x20);
    sendRequest(&request, 5, 0x38, 2);
}
