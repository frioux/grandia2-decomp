#include "common.h"
/* score 315: the sound driver start; a table address order and the final stores are scheduled differently. */
/* G: 8 */

typedef struct  {
    s32 lsn;
    s32 size;
    s32 pad[2];
} FsInfo;
typedef struct  {
    u8 pad0[0x50];
    s32 ready;
} Driver;
typedef struct  {
    s32 index;
    s32 text;
} Header;
typedef struct  {
    s32 a;
    s32 b;
    f32 c;
} Fade;
extern f32 D_00401700;
extern volatile f32 D_00401704;
extern s32 sdSoundTable;
extern Driver *D_004017A0;
extern char D_004018C0[];
extern char D_004018C8[];
extern char D_004018D0[];
extern s32 D_004018F0;
extern s32 D_004018F4;
extern s32 D_004018F8;
extern s32 D_004018AC;
extern s32 D_004018EC;
extern s32 D_00401A44;
extern s32 D_003F4000[];
extern s32 D_003F4400[];
extern s32 D_003F4800[];
extern char D_003F4EB8[];
extern char D_003F4EE8[];
extern s32 D_003F4C00[];
extern Fade D_003F4C10;
extern u32 sdStzIndex[];

s32 iopCommand(s32, s32, s32, s32);
void iopDelay(void);
void iopUpdate(void);
f32 powf(f32, f32);
char *func_0027C020(char *, char *);
s32 sscanf(const char *, const char *, ...);
char *strcpy(char *, const char *);
s32 fsFind(char *, FsInfo *);
s32 fsReadFile(char *, void *);
void func_0027B9F0(void);
s32 vblankCount(void);

s32 func_00279E30(Header *header) {
    FsInfo info;
    char line[0x80];
    s32 value[2];
    char *p;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    f32 k;
    a = 10000;
    b = 10000;
    c = 9900;
    iopCommand(0x200, 0, 0, 0);
    k = D_00401700;
    sdSoundTable = header->index;
    iopUpdate();
    for (i = 0; i < 0x100; i++) {
        D_003F4000[i] = ((s32) (powf(D_00401704, (f32) i) * k)) - 57;
        b = (b * 9800) / 10000;
        D_003F4800[i] = 10000 - c;
        D_003F4400[i] = a;
        a = 10000 / (i + 1);
        c = (b * 9850) / 10000;
    }
    do {
        iopDelay();
        iopUpdate();
    }
    while (D_004017A0->ready == 0);
    p = func_0027C020(line, (char *) header->text);
    sscanf(line, D_004018C0, &D_004018F0);
    p = func_0027C020(line, p);
    sscanf(line, D_004018C0, &D_004018F4);
    p = func_0027C020(line, p);
    sscanf(line, D_004018C0, &D_004018F8);
    for (i = 0; i < D_004018F0; i++) {
        p = func_0027C020(line, p);
        sscanf(line + 2, D_004018C8, value);
        iopCommand(0x202, i, value[0], 0);
    }
    iopUpdate();
    iopDelay();
    for (i = 0; i < D_004018F4; i++) {
        p = func_0027C020(line, p);
        sscanf(line + 2, D_004018D0, &value[0], &value[1]);
        iopCommand(0x204, i, value[0], value[1]);
    }
    p = func_0027C020(line, p);
    strcpy(D_003F4EE8, line);
    p = func_0027C020(line, p);
    strcpy(D_003F4EB8, line);
    if ((fsReadFile(D_003F4EE8, sdStzIndex) < 0) || (fsFind(D_003F4EB8, &info) < 0)) {
        return -1;
    }
    D_003F4C00[2] = 0;
    D_003F4C00[1] = 0;
    D_004018EC = info.lsn;
    D_003F4C10.a = 0;
    D_003F4C00[0] = 0;
    D_003F4C10.b = 0;
    D_003F4C10.c = 1.0f;
    func_0027B9F0();
    D_004018AC = 1;
    D_00401A44 = vblankCount();
    return 0;
}
