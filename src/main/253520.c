#include "common.h"

void func_00253520(void) {
}

void func_00253528(void) {
}

void func_00253530(void) {
}

void func_00253538(void) {
}

typedef struct {
    s8 bytes[8];
} Stamp;

typedef struct {
    s32 port;
    char path[0x20];
    char name[0x20];
    void *data;
    u32 size;
    Stamp stamp;
    s32 unk54;
    u8 pad58[8];
    s32 result;
} SaveWork;

typedef struct {
    char magic[6];
    s16 titleBreak;
    u8 pad8[4];
    s32 translucency;
    s32 background[4][4];
    f32 lightDirection[3][4];
    f32 lightColor[3][4];
    f32 ambient[4];
    char title[0x44];
    char listIcon[0x40];
    char copyIcon[0x40];
    char deleteIcon[0x40];
    u8 pad1C4[0x200];
} IconSys;

typedef struct {
    s32 v[4][4];
} Colors;

typedef struct {
    f32 v[3][4];
} Lights;

typedef struct {
    f32 v[4];
} Ambient;

extern s32 D_002E6520;
extern s32 D_002E6524;
extern SaveWork D_002E6678;
extern Colors D_002E65A0;
extern Lights D_002E65E0;
extern Lights D_002E6610;
extern Ambient D_002E6640;
extern char D_002E6650[];
extern IconSys D_0040A308;
extern s32 D_0040A294;
extern void func_00252888(void);
extern s32 func_002528F0(s32);
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, s32, u32);
extern s32 sprintf(char *, const char *, ...);

/* Start saving: fill in the work area and the icon description. */
s32 func_00253540(s32 port, const char *name, void *data, s32 sectors, Stamp *stamp, s32 unk) {
    s32 slot;

    func_00252888();
    if (D_002E6520 != 0) {
        return -1;
    }
    D_002E6520 = 1;
    D_002E6524 = 0;
    D_002E6678.port = func_002528F0(port);
    D_002E6678.data = data;
    D_002E6678.size = sectors << 9;
    D_002E6678.stamp = *stamp;
    D_002E6678.unk54 = unk;
    D_002E6678.result = 0;
    strcpy(D_002E6678.name, name);
    D_002E6678.path[0] = '/';
    strcpy(D_002E6678.path + 1, name);
    D_0040A294 = 0;
    {
        char first[4] = STR_003FABA0;
        char second[4] = STR_003FABA0;

        slot = name[14] + (name[13] - '0') * 10 - 0x2F;
        memset(&D_0040A308, 0, 0x3C4);
        strcpy(D_0040A308.magic, STR_003FABA8);
        first[1] += slot % 10;
        second[1] += slot / 10;
        sprintf(D_0040A308.title, STR_003FABB0, second, first);
    }
    D_0040A308.titleBreak = 0x20;
    D_0040A308.translucency = 0x60;
    *(Colors *)D_0040A308.background = D_002E65A0;
    *(Lights *)D_0040A308.lightDirection = D_002E65E0;
    *(Lights *)D_0040A308.lightColor = D_002E6610;
    *(Ambient *)D_0040A308.ambient = D_002E6640;
    strcpy(D_0040A308.listIcon, D_002E6650);
    strcpy(D_0040A308.copyIcon, D_002E6650);
    strcpy(D_0040A308.deleteIcon, D_002E6650);
    return 0;
}
