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

extern s32 mcScreenState;
extern s32 mcScreenStep;
extern SaveWork mcWork;
extern Colors mcIconSysBackground;
extern Lights mcIconSysLightDirection;
extern Lights mcIconSysLightColor;
extern Ambient mcIconSysAmbient;
extern char mcIconFileName[];
extern IconSys mcIconSys;
extern s32 mcSaveProgress;
extern void mcSyncWait(void);
extern s32 mcPortOfDrive(s32);
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, s32, u32);
extern s32 sprintf(char *, const char *, ...);

/* Start saving: fill in the work area and the icon description. */
s32 mcSaveStart(s32 port, const char *name, void *data, s32 sectors, Stamp *stamp, s32 unk) {
    s32 slot;

    mcSyncWait();
    if (mcScreenState != 0) {
        return -1;
    }
    mcScreenState = 1;
    mcScreenStep = 0;
    mcWork.port = mcPortOfDrive(port);
    mcWork.data = data;
    mcWork.size = sectors << 9;
    mcWork.stamp = *stamp;
    mcWork.unk54 = unk;
    mcWork.result = 0;
    strcpy(mcWork.name, name);
    mcWork.path[0] = '/';
    strcpy(mcWork.path + 1, name);
    mcSaveProgress = 0;
    {
        char first[4] = STR_003FABA0;
        char second[4] = STR_003FABA0;

        slot = name[14] + (name[13] - '0') * 10 - 0x2F;
        memset(&mcIconSys, 0, 0x3C4);
        strcpy(mcIconSys.magic, STR_003FABA8);
        first[1] += slot % 10;
        second[1] += slot / 10;
        sprintf(mcIconSys.title, STR_003FABB0, second, first);
    }
    mcIconSys.titleBreak = 0x20;
    mcIconSys.translucency = 0x60;
    *(Colors *)mcIconSys.background = mcIconSysBackground;
    *(Lights *)mcIconSys.lightDirection = mcIconSysLightDirection;
    *(Lights *)mcIconSys.lightColor = mcIconSysLightColor;
    *(Ambient *)mcIconSys.ambient = mcIconSysAmbient;
    strcpy(mcIconSys.listIcon, mcIconFileName);
    strcpy(mcIconSys.copyIcon, mcIconFileName);
    strcpy(mcIconSys.deleteIcon, mcIconFileName);
    return 0;
}
