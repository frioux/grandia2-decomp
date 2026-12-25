#include "common.h"

extern char D_0023D4E0[];
extern char D_0023D4F0[];

s32 DebugLoadFile(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    (*(s32 (**)(char *))0x100300)(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))0x100384)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))0x100354)(file, info);
        (*(s32 (**)(s32, s32 *))0x100350)(file, &info[1]);
        data = (*(s32 (**)(s32))0x1017A8)(info[1] << 11);
        (*(s32 (**)(s32, s32, s32))0x10038C)(file, info[1], data);
        (*(void (**)(s32))0x100308)(file);
        (*(s32 (**)(char *))0x100300)(D_0023D4F0);
    }
    return data;
}

s32 func_001815F0(char *name) {
    s32 info[4];
    s32 file;
    s32 data;

    (*(s32 (**)(char *))0x100300)(D_0023D4E0);
    file = (*(s32 (**)(char *, s32))0x100384)(name, 0);
    if (file == 0) {
        return 0;
    }
    {
        (*(s32 (**)(s32, s32 *))0x100354)(file, info);
        (*(s32 (**)(s32, s32 *))0x100350)(file, &info[1]);
        data = (*(s32 (**)(s32))0x1017A8)(info[1] << 11);
        (*(s32 (**)(s32, s32, s32))0x10038C)(file, info[1], data);
        (*(void (**)(s32))0x100308)(file);
        (*(s32 (**)(char *))0x100300)(D_0023D4F0);
    }
    return data;
}
