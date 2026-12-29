/* score 385 - the 1 of the two halfwords and of the call is one register on the disc */
#include "common.h"
#include "slots.h"

typedef struct {
    char file[0x12];
    char name[0x22];
    char title[0x10];
    DT data;
    IT icon;
    s16 unk4C;
    s16 unk4E;
    s32 unk50;
    s16 unk54;
    BT buffer;
    s32 size;
} SaveRequest;

extern u8 *gSaveImageData;
extern u8 *gMenuCardIcons;
extern s32 gSaveFileBuffer;
extern u8 *D_002395BC;
extern s32 D_002395C0;

extern s32 gMcOperation;
extern char D_00244AD8[];
extern char D_00244AE8[];
extern void SaveFileName(u8, char *);
extern s32 MenuPickRandomMember(void);
extern void SaveGameBuild(u8 *);
extern void FontCodeFromChar(u16 *, u16 *);
extern s32 McSaveStartDated(s32, char *, s32, s32);

u32 func_00206218(s32 port, s32 file) {
    SaveRequest request;
    char title[0x10];
    char path[0x20];
    char name[0x30];
    u16 wide;
    u16 code;
    u8 *data;
    u8 *icon;
    s32 iconSize;
    u8 *text;
    s32 length = 9;
    s32 member;
    s32 picked;
    s32 result;
    s32 status;

    (*(void (**)(void *, s32, s32)) memsetSlot)(title, 0, 0x10);
    (*(void (**)(void *, s32, s32)) memsetSlot)(&request, 0, 0x60);
    (*(void (**)(void *, s32, s32)) memsetSlot)(name, 0, 0x22);
    SaveFileName(file, path);
    picked = MenuPickRandomMember();
    if (picked >= 9) {
        picked = 0;
    }
    member = picked;
    data = gMenuCardIcons + (member << 11);
    icon = data + 0x20;
    iconSize = D_002395C0;
    gSaveImageData = D_002395BC;
    SaveGameBuild(gSaveImageData);
    gSaveImageData[0xE71] = member;
    text = gSaveImageData + 0x14;
    (*(s32(**)(void *, char *)) strcpySlot)(name, D_00244AD8);
    do {
        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] + (code << 8);
            text += 2;
        } else {
            code = text[0];
            text++;
        }
        FontCodeFromChar(&wide, &code);
        if (wide != 0x8145) {
            if ((u32) (wide - 0x81) < 0x1F || (u32) (wide - 0xE0) < 0x1D) {
                name[length++] = wide >> 8;
                name[length++] = wide;
            } else {
                name[length++] = wide;
            }
        }
        if (length >= 0x20)
            break;
    } while (text[0] >= 0x20);
    strcpy(request.file, D_00244AE8);
    (*(void (**)(void *, char *)) strcpySlot)(request.name, name);
    memcpy(request.title, title, 0x10);
    request.data = data;
    request.size = 0xE84;
    request.icon = icon;
    request.unk4E = request.unk4C = 1;
    request.unk50 = iconSize;
    request.buffer = gSaveImageData;
    request.unk54 = 0;
    if ((*(s32(**)(s32, s32, s32, s32)) func_002529D8_2Slot)

            (1, 0, 0xE84, 1) == 0xFFFFFF00) {
        return 0xFFFFFF00;
    }
    result = (*(s32(**)(s32, void *)) OccLoad_2Slot)(gSaveFileBuffer, &request);
    if (result >= 0) {
        status = McSaveStartDated(port, path, gSaveFileBuffer, result);
        if (status == 0) {
            gMcOperation = 2;
        }
        return status;
    }
    return result;
}
