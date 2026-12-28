/* score 75: the saved registers holding the name and the -2 are swapped. */
#include "common.h"

typedef struct  {
    u32 size;
    u16 clusters;
    u8 unk6;
    u8 unk7;
    u16 unk8;
    u16 attributes;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u8 unk11;
} Info;
typedef struct  {
    u8 unk0[9];
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u16 attributes;
    u32 size;
} Entry;
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 sceMcChdir(s32, s32, char *, char *);
extern s32 sceMcGetDir(s32, s32, const char *, u32, s32, void *);
extern char *strcpy(char *, const char *);
extern s32 func_002528F0(s32);
extern void func_00252888(void);
extern Entry D_0040A200;

s32 func_00252EE0(s32 slot, const char *name, Info *info) {
    char path[32];
    s32 cmd;
    s32 result;
    s32 port;
    s32 status;
    path[0] = '/';
    strcpy(&path[1], name);
    port = func_002528F0(slot);
    func_00252888();
    status = sceMcChdir(port, 0, path, 0);
    if (status < 0) {
        return -0xFB;
    }
    if (status != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == (-2)) {
        return -0xFD;
    }
    if (result == (-4)) {
        return -0xFB;
    }
    if (result < (-10)) {
        return -0xFF;
    }
    status = sceMcGetDir(port, 0, name, 0, 1, &D_0040A200);
    if (status < 0) {
        return -0xFB;
    }
    if (status != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == 0) {
        return -0xFB;
    }
    if (result == 1) {
        info->clusters = (D_0040A200.size + 0x1FF) >> 9;
        info->size = D_0040A200.size;
        info->unk6 = 0;
        info->unk7 = 0;
        info->unk8 = 0;
        info->attributes = D_0040A200.attributes;
        info->second = D_0040A200.second;
        info->minute = D_0040A200.minute;
        info->hour = D_0040A200.hour;
        info->day = D_0040A200.day;
        info->month = D_0040A200.month;
        info->unk11 = 0;
        return 0;
    }
    do {
        if (result == (-2)) {
            return -0xFD;
        }
    }
    while (0);
    return (result < (-10)) ? (-0xFF) : (-0xFB);
}
