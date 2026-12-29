#include "common.h"

extern u32 movPlayerStatus;
extern void movResetColors(void);

void movReset(void) {
    movPlayerStatus = 0xFFFFFFFF;
    movResetColors();
}
