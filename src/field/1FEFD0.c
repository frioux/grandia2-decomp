#include "common.h"
#include "slots.h"

extern u8 *gFieldMapData;
extern char gFieldMapVersionText[];
extern s32 __extendsfdf2(f32);

char *FieldMapVersionString(void) {
    if (gFieldMapData == 0) {
        return 0;
    }
    (*(void (**)(char *, char *, s32))sprintfSlot)(gFieldMapVersionText, STR_002446D0,
                                                __extendsfdf2(*(s32 *)(gFieldMapData + 4) * 0.001f));
    return gFieldMapVersionText;
}
