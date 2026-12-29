#include "common.h"
#include "slots.h"

extern s32 CardOperationCallback;
extern s32 CardProgressCallback;

void CardSetCallbacks(void) {
    mcSetCompleteCallback(&CardOperationCallback);
    mcSetProgressCallback(&CardProgressCallback);
}
