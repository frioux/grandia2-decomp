// Parked: score 500. Prologue order and the registers of the file pointer differ.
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
extern File17AAD8 *gCardFileList;
extern u8 titleCardTextTexList[];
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
extern void TextDrawSjisProportional();
extern void TextRenderSjisString();

void CardDrawRow(s32 which, s32 row) {
    Line17AAD8 line;
    File17AAD8 *file = &gCardFileList[which];
    char *new_var;
    s32 y = (row & 0xF) + 4;
    s32 kind = which & 0xF000;
    line.tex = titleCardTextTexList;
    line.row = y;
    line.width = 0x200;
    line.height = 0x18;
    new_var = (char *) (&gCardFileList[which]);
    line.x = 0;
    line.y = 0;
    line.maxWidth = 0x200;
    switch (kind) {
        case 0x1000:
            CardDrawMessage(D_0018C858);
            break;
        case 0x2000:
            CardDrawMessage(D_0018C85C);
            break;
        case 0x3000:
            TextDrawSjisProportional(D_0018C860, titleCardTextTexList, y, 0x200);
            break;
        case 0x4000:
            TextDrawSjisProportional(D_0018C864, titleCardTextTexList, y, 0x200);
            break;
        case 0x5000:
            TextDrawSjisProportional(D_0018C868, titleCardTextTexList, y, 0x200);
            break;
        case 0x6000:
            TextDrawSjisProportional(D_0018C86C, titleCardTextTexList, y, 0x200);
            TextDrawSjisProportional(D_0018C828, titleCardTextTexList, 0xF, 0x80);
            break;
        case 0x7000:
            CardDrawMessage(D_0018C870);
            TextDrawSjisProportional(D_0018C828, titleCardTextTexList, 0xF, 0x80);
            break;
        case 0x8000:
            CardDrawMessage(D_0018C874);
            break;
        case 0x9000:
            TextDrawSjisProportional(D_0018C878, titleCardTextTexList, y, 0x200);
            TextDrawSjisProportional(D_0018C828, titleCardTextTexList, 0xF, 0x80);
            break;
        default:
            line.width = 0x1B0;
            line.text = ((char *) file) + 0xC;
            line.text = new_var + 0xC;
            TextRenderSjisString(&line, 0x20);
            break;
    }
}
