/* score 2502 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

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
extern u8 *gSaveImageData;
extern s32 gMenuCardIcons;
extern s32 gSaveFileBuffer;
extern u8 *D_002395BC;
extern s32 D_002395C0;
extern s32 gMcOperation;
extern u8 D_00244AD8[];
extern u8 D_00244AE8[];
extern void SaveFileName(u8, char *);
extern s32 MenuPickRandomMember(void);
extern void SaveGameBuild(u8 *);
extern void FontCodeFromChar(u16 *, u16 *);
extern s32 McSaveStartDated(s32, char *, char *, s32);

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
    (*((void (**)(void *, s32, s32)) memsetSlot))(title, 0, 0x10);
    (*((void (**)(void *, s32, s32)) memsetSlot))(&request, 0, 0x60);
    (*((void (**)(void *, s32, s32)) memsetSlot))(name, 0, 0x22);
    SaveFileName(file, name2);
    chapter = MenuPickRandomMember();
    if (chapter >= 9) {
        chapter = 0;
    }
    data = ((u8 *) gMenuCardIcons) + (chapter << 11);
    gSaveImageData = D_002395BC;
    SaveGameBuild(D_002395BC);
    gSaveImageData[0xE71] = chapter;
    length = 9;
    entry = gSaveImageData + 0x14;
    strcpy(name, D_00244AD8, port);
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
    (*((void (**)(void *, u8 *)) strcpySlot))(&request, D_00244AE8);
    do {
        (*((void (**)(void *, char *)) strcpySlot))(request.path + 0x12, name);
    }
    while (0);
    memcpy(request.path + 0x34, title, 0x10);
    request.data = data;
    request.size = 0xE84;
    request.icon = data + 0x20;
    request.unk4C = 0x0;
    request.unk50 = D_002395C0;
    request.buffer = gSaveImageData;
    request.unk4E = 0x0;
    request.unk54 = 0;
    if ((*((s32 (**)(s32, s32, s32, s32)) func_002529D8_2Slot))(1, 0, 0xE84, 1) != (-0x100)) {
        result = (*((s32 (**)(s32, void *)) OccLoad_2Slot))(gSaveFileBuffer, &request);
        if (result >= 0) {
            result = McSaveStartDated(port, name2, (char *) gSaveFileBuffer, result);
            do {
                if (result == 0) {
                    gMcOperation = 2;
                }
            }
            while (0);
        }
        return result;
    }
    return -0x100;
}
