#include "common.h"

extern void func_00254EA8();
extern void func_0025EAB8();
extern void func_0025F078();
extern void func_0025F288();
extern void func_0025F458();
extern void func_0025F620(s32);
extern void njExitSystem();

void func_00250D98(void) {
    func_00254EA8();
    func_0025F458();
    func_0025EAB8();
    njExitSystem();
    func_0025F288();
    func_0025F078();
    func_0025F620(0xF);
}

extern s32 D_002AF384;
extern s32 D_002AF388;
extern s32 D_002AF390;
extern s32 D_002AF394;
extern s32 D_002AF4C8;
extern void func_00251E60(const char *);
extern void *func_00255330(const char *, s32);
extern void func_00254F70(void *, s32 *);
extern void func_00251F00(void *, s32, void *);
extern void func_00254D90(void *);
extern s32 func_00250FC0(const char *, char *, s32 *);
extern void *func_0025F090(s32);
extern void EffSpawnModelEffects(void *);
extern char *strstr(const char *, const char *);
extern s32 sscanf(const char *, const char *, ...);

/* Read the settings of the game's own section of the configuration file. */
void func_00250DE0(void) {
    char line[0x100];
    s32 size;
    s32 pos;
    s32 ours = 0;
    s32 sectors;
    void *file;
    char *text;

    func_00251E60(STR_003FA998);
    file = func_00255330(STR_003FA9A0, 0);
    if (file == 0) {
        return;
    }
    func_00254F70(file, &size);
    sectors = (size + 0x7FF) >> 11;
    text = func_0025F090(sectors << 11);
    func_00251F00(file, sectors, text);
    func_00254D90(file);
    text[size] = 0;
    pos = 0;
    while (func_00250FC0(text, line, &pos) != -1) {
        if (line[0] == '[') {
            ours = 0;
        }
        if (strstr(line, STR_003FA9B0) != 0) {
            ours = 1;
        } else if (ours != 0) {
            if (strstr(line, STR_003FA9C0) != 0) {
                sscanf(line, STR_003FA9D0, &D_002AF390);
            } else if (strstr(line, STR_003FA9E8) != 0) {
                sscanf(line, STR_003FA9F8, &D_002AF4C8);
            } else if (strstr(line, STR_003FAA10) != 0) {
                sscanf(line, STR_003FAA20, &D_002AF384);
            } else if (strstr(line, STR_003FAA30) != 0) {
                sscanf(line, STR_003FAA40, &D_002AF394);
            } else if (strstr(line, STR_003FAA50) != 0) {
                sscanf(line, STR_003FAA58, &D_002AF388);
            }
        }
    }
    EffSpawnModelEffects(text);
}
