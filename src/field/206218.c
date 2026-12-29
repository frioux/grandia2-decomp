#include "common.h"
#include "slots.h"

/* what a memory card file is made from: the Dreamcast library's file header */
typedef struct {
    char vmsComment[0x12];
    char bootComment[0x22];
    char gameId[0x10];
    u8 *iconPalette;
    u8 *iconData;
    s16 iconCount;
    s16 iconSpeed;
    u8 *visual;
    s16 visualType;
    u8 *save;
    s32 saveSize;
} BackupHeader;

#define SAVE_SIZE 0xE84
#define BackupFileSize ((s32 (*)(s32, s32, s32)) * (s32 *) buCalcBackupFileSizeSlot)
#define BackupFileMake (*(s32(**)(s32, BackupHeader *)) buMakeBackupFileImageSlot)

extern u8 *gSaveImageData;
extern u8 *gMenuCardIcons;
extern s32 gSaveFileBuffer;
extern u8 *D_002395BC;
extern u8 *D_002395C0;

extern s32 gMcOperation;
extern char D_00244AD8[];
extern char D_00244AE8[];
extern void SaveFileName(u8, char *);
extern s32 MenuPickRandomMember(void);
extern void SaveGameBuild(u8 *);
extern void FontCodeFromChar(u16 *, u16 *);
extern s32 McSaveStartDated(s32, char *, s32, s32);

/* starts writing a save file: its comment comes from the save's own title */
u32 SaveFileWriteStart(s32 port, s32 file) {
    BackupHeader header;
    char title[0x10];
    char path[0x20];
    char name[0x30];
    u16 wide;
    u16 code;
    u8 *palette;
    u8 *icon;
    u8 *visual;
    u8 *text;
    s32 length = 9;
    s32 member;
    s32 picked;
    s32 result;
    s32 status;

    (*(void (**)(void *, s32, s32)) memsetSlot)(title, 0, 0x10);
    (*(void (**)(void *, s32, s32)) memsetSlot)(&header, 0, 0x60);
    (*(void (**)(void *, s32, s32)) memsetSlot)(name, 0, 0x22);
    SaveFileName(file, path);
    picked = MenuPickRandomMember();
    if (picked >= 9) {
        picked = 0;
    }
    member = picked;
    palette = gMenuCardIcons + (member << 11);
    icon = palette + 0x20;
    visual = D_002395C0;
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
    (*(void (**)(void *, char *)) strcpySlot)(header.vmsComment, D_00244AE8);
    (*(s32(**)(void *, char *)) strcpySlot)(header.bootComment, name);
    (*(s32(**)(void *, void *, s32)) memcpySlot)(header.gameId, title, 0x10);
    header.iconPalette = palette;
    header.saveSize = SAVE_SIZE;
    header.iconData = icon;
    header.iconSpeed = header.iconCount = 1;
    header.visual = visual;
    header.save = gSaveImageData;
    header.visualType = 0;
    if (BackupFileSize(1, 0, SAVE_SIZE) == 0xFFFFFF00) {
        return 0xFFFFFF00;
    }
    result = BackupFileMake(gSaveFileBuffer, &header);
    if (result >= 0) {
        status = McSaveStartDated(port, path, gSaveFileBuffer, result);
        if (status == 0) {
            gMcOperation = 2;
        }
        return status;
    }
    return result;
}
