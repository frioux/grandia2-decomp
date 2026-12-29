#include "common.h"
#include "slots.h"

extern u8 *gFieldMapData;
extern char D_002472D0[];
extern s32 fptodp(f32);

char *FieldMapVersionString(void) {
    if (gFieldMapData == 0) {
        return 0;
    }
    (*(void (**)(char *, char *, s32))sprintfSlot)(D_002472D0, STR_002446D0,
                                                fptodp(*(s32 *)(gFieldMapData + 4) * 0.001f));
    return D_002472D0;
}
