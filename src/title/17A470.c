#include "common.h"
#include "slots.h"

extern s32 CardOperationCallback;
extern s32 CardProgressCallback;

void CardSetCallbacks(void) {
    func_002544B0(&CardOperationCallback);
    func_002544D0(&CardProgressCallback);
}
