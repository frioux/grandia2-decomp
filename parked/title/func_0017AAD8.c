// Parked: score 985. Prologue order and the registers of the file pointer differ.
#include "common.h"

typedef struct  {
    void *tex;
    s32 row;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 maxWidth;
    char *text;
} Line17AAD8;
typedef struct  {
    u8 unk0[0x3C];
} File17AAD8;
extern File17AAD8 *D_0018BA80;
extern u8 D_00187C50[];
extern char *D_0018C828;
extern char *D_0018C858;
extern char *D_0018C85C;
extern char *D_0018C860;
extern char *D_0018C864;
extern char *D_0018C868;
extern char *D_0018C86C;
extern char *D_0018C870;
extern char *D_0018C874;
extern char *D_0018C878;
extern volatile unsigned long long CardDrawMessage();
extern void func_0017EB20();
extern void func_0017EF48();

void func_0017AAD8(s32 which, s32 row) {
    Line17AAD8 line;
    File17AAD8 *file = &D_0018BA80[which];
    char *new_var;
    s32 y = (row & 0xF) + 4;
    s32 kind = which & 0xF000;
    line.tex = D_00187C50;
    line.row = y;
    line.width = 0x200;
    line.height = 0x18;
    new_var = (char *) (&D_0018BA80[which]);
    line.x = 0;
    line.y = 0;
    line.maxWidth = 0x200;
    switch (kind) {
        case 0x1000:
            CardDrawMessage(D_0018C858, 0x200);
            break;
        case 0x2000:
            CardDrawMessage(D_0018C85C, 0x200);
            break;
        case 0x3000:
            func_0017EB20(D_0018C860, D_00187C50, y, 0x200);
            break;
        case 0x4000:
            func_0017EB20(D_0018C864, D_00187C50, y, 0x200);
            break;
        case 0x5000:
            func_0017EB20(D_0018C868, D_00187C50, y, 0x200);
            break;
        case 0x6000:
            func_0017EB20(D_0018C86C, D_00187C50, y, 0x200);
            func_0017EB20(D_0018C828, D_00187C50, 0xF, 0x80);
            break;
        case 0x7000:
            CardDrawMessage(D_0018C870, 0x200);
            func_0017EB20(D_0018C828, D_00187C50, 0xF, 0x80);
            break;
        case 0x8000:
            CardDrawMessage(D_0018C874, 0x200);
            break;
        case 0x9000:
            func_0017EB20(D_0018C878, D_00187C50, y, 0x200);
            func_0017EB20(D_0018C828, D_00187C50, 0xF, 0x80);
            break;
        default:
            line.width = 0x1B0;
            line.text = ((char *) file) + 0xC;
            line.text = new_var + 0xC;
            func_0017EF48(&line, 0x20);
            break;
    }
}
