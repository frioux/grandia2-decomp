#include "common.h"

typedef struct {
    u16 kind;
    s16 values[4];
} Setting;

typedef struct {
    u8 pad0[0x20];
    Setting setting;
} Command;

extern void FldLensFlareSetColor(s16, s16 *);

void OccLensFlareForward(Command *command) {
    Setting *setting = &command->setting;
    s16 values[4];

    if (setting->kind < 8) {
        values[0] = setting->values[0];
        values[1] = setting->values[1];
        values[2] = setting->values[2];
        values[3] = setting->values[3];
        FldLensFlareSetColor(setting->kind, values);
    }
}
