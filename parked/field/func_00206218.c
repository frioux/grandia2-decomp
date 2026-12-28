/* score 2502 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    char path[0x44];
    void *data;
    void *icon;
    s16 unk4C;
    s16 unk4E;
    s32 unk50;
    s16 unk54;
    u8 pad56[2];
    void *buffer;
    s32 size;
} S206218Request;
extern u8 *D_0023A38C;
extern s32 D_0023A3AC;
extern s32 D_002395B8;
extern u8 *D_002395BC;
extern s32 D_002395C0;
extern s32 D_002395C4;
extern u8 D_00244AD8[];
extern u8 D_00244AE8[];
extern void func_00204E70(u8, char *);
extern s32 func_001A17C0(void);
extern void func_00204EA8(u8 *);
extern void FontCodeFromChar(u16 *, u16 *);
extern s32 func_002043E0(s32, char *, char *, s32);

s32 func_00206218(s32 port, s32 file) {
    S206218Request request;
    char title[0x10];
    char name[0x22];
    u16 wide;
    u16 next;
    char name2[0x20];
    s32 length;
    s32 chapter;
    u8 *entry;
    u8 *text;
    s32 result;
    u8 *data;
    (*((void (**)(void *, s32, s32)) 0x10199C))(title, 0, 0x10);
    (*((void (**)(void *, s32, s32)) 0x10199C))(&request, 0, 0x60);
    (*((void (**)(void *, s32, s32)) 0x10199C))(name, 0, 0x22);
    func_00204E70(file, name2);
    chapter = func_001A17C0();
    if (chapter >= 9) {
        chapter = 0;
    }
    data = ((u8 *) D_0023A3AC) + (chapter << 11);
    D_0023A38C = D_002395BC;
    func_00204EA8(D_002395BC);
    D_0023A38C[0xE71] = chapter;
    length = 9;
    entry = D_0023A38C + 0x14;
    (*((s32 (**)()) 0x1019AC))(name, D_00244AD8, port);
    while (length < 0x20) {
        if (entry[1] >= 0xF0) {
            next = entry[1];
            next = entry[0] + (next << 8);
            entry += 2;
        } else {
            next = entry[0];
            entry++;
        }
        FontCodeFromChar(&wide, &next);
        if (next < 0x20) {
            break;
        }
        if (wide == 0x8145) {
            continue;
        }
        if ((((u16) (wide - 0x81)) < 0x1F) || (((u16) (wide - 0xE0)) < 0x1D)) {
            name[length++] = wide >> 8;
            name[length++] = wide;
        } else {
            name[length++] = wide;
        }
    }
    (*((void (**)(void *, u8 *)) 0x1019AC))(&request, D_00244AE8);
    do {
        (*((void (**)(void *, char *)) 0x1019AC))(request.path + 0x12, name);
    }
    while (0);
    (*((void (**)(void *, void *, s32)) 0x1019A0))(request.path + 0x34, title, 0x10);
    request.data = data;
    request.size = 0xE84;
    request.icon = data + 0x20;
    request.unk4C = 0x0;
    request.unk50 = D_002395C0;
    request.buffer = D_0023A38C;
    request.unk4E = 0x0;
    request.unk54 = 0;
    if ((*((s32 (**)(s32, s32, s32, s32)) 0x100204))(1, 0, 0xE84, 1) != (-0x100)) {
        result = (*((s32 (**)(s32, void *)) 0x100268))(D_002395B8, &request);
        if (result >= 0) {
            result = func_002043E0(port, name2, (char *) D_002395B8, result);
            do {
                if (result == 0) {
                    D_002395C4 = 2;
                }
            }
            while (0);
        }
        return result;
    }
    return -0x100;
}
