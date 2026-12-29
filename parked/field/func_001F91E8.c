#include "common.h"
#include "slots.h"

typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 unk7;
    u8 unk8;
} RtcDate;

extern void FieldVSyncInstall(void);
extern void func_001F8CF8(void);
extern void func_001F8DF8(void);
extern void FieldDrawInit(void);
extern void func_001F9128(void);
extern void FieldSetState(s32);
extern void TexSystemInit(s32);
extern s32 D_00239370;
extern s32 D_00239420;
extern u8 D_0023980E;

/* the field's start: sets everything up and enters state 0 */
void func_001F91E8(void) {
    RtcDate date;
    s32 seed;

    D_00239370 = 1;
    func_001F8DF8();
    FieldVSyncInstall();
    (*(void (**)(RtcDate *)) syRtcGetDateSlot)(&date);
//{
    seed = date.year + date.unk8 + (date.hour + date.second) + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = (date.year + date.unk8) + (date.hour + date.second) + ((date.minute + date.unk7) + (date.month + date.day));
//|
    seed = date.year + date.unk8 + date.hour + date.second + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + (date.month + date.day + date.minute + date.unk7);
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = (date.unk8 + date.year) + (date.hour + date.second) + ((date.minute + date.unk7) + (date.month + date.day));
//|
    seed = date.unk8 + date.year + date.hour + date.second + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + (date.month + date.day + date.minute + date.unk7);
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = (date.year + date.unk8) + (date.second + date.hour) + ((date.minute + date.unk7) + (date.month + date.day));
//|
    seed = date.year + date.unk8 + date.second + date.hour + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + (date.month + date.day + date.minute + date.unk7);
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = (date.unk8 + date.year) + (date.second + date.hour) + ((date.minute + date.unk7) + (date.month + date.day));
//|
    seed = date.unk8 + date.year + date.second + date.hour + ((date.month + date.day) + (date.minute + date.unk7));
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + (date.month + date.day + date.minute + date.unk7);
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = (date.year + date.unk8) + (date.hour + date.second) + ((date.unk7 + date.minute) + (date.month + date.day));
//|
    seed = date.year + date.unk8 + date.hour + date.second + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + (date.month + date.day + date.unk7 + date.minute);
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = (date.unk8 + date.year) + (date.hour + date.second) + ((date.unk7 + date.minute) + (date.month + date.day));
//|
    seed = date.unk8 + date.year + date.hour + date.second + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + (date.month + date.day + date.unk7 + date.minute);
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = (date.year + date.unk8) + (date.second + date.hour) + ((date.unk7 + date.minute) + (date.month + date.day));
//|
    seed = date.year + date.unk8 + date.second + date.hour + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + (date.month + date.day + date.unk7 + date.minute);
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = (date.unk8 + date.year) + (date.second + date.hour) + ((date.unk7 + date.minute) + (date.month + date.day));
//|
    seed = date.unk8 + date.year + date.second + date.hour + ((date.month + date.day) + (date.unk7 + date.minute));
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + (date.month + date.day + date.unk7 + date.minute);
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = (date.year + date.unk8) + (date.hour + date.second) + ((date.minute + date.unk7) + (date.day + date.month));
//|
    seed = date.year + date.unk8 + date.hour + date.second + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + (date.day + date.month + date.minute + date.unk7);
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = (date.unk8 + date.year) + (date.hour + date.second) + ((date.minute + date.unk7) + (date.day + date.month));
//|
    seed = date.unk8 + date.year + date.hour + date.second + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + (date.day + date.month + date.minute + date.unk7);
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = (date.year + date.unk8) + (date.second + date.hour) + ((date.minute + date.unk7) + (date.day + date.month));
//|
    seed = date.year + date.unk8 + date.second + date.hour + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + (date.day + date.month + date.minute + date.unk7);
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = (date.unk8 + date.year) + (date.second + date.hour) + ((date.minute + date.unk7) + (date.day + date.month));
//|
    seed = date.unk8 + date.year + date.second + date.hour + ((date.day + date.month) + (date.minute + date.unk7));
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + (date.day + date.month + date.minute + date.unk7);
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = (date.year + date.unk8) + (date.hour + date.second) + ((date.unk7 + date.minute) + (date.day + date.month));
//|
    seed = date.year + date.unk8 + date.hour + date.second + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = date.year + date.unk8 + (date.hour + date.second) + (date.day + date.month + date.unk7 + date.minute);
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = (date.unk8 + date.year) + (date.hour + date.second) + ((date.unk7 + date.minute) + (date.day + date.month));
//|
    seed = date.unk8 + date.year + date.hour + date.second + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = date.unk8 + date.year + (date.hour + date.second) + (date.day + date.month + date.unk7 + date.minute);
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = (date.year + date.unk8) + (date.second + date.hour) + ((date.unk7 + date.minute) + (date.day + date.month));
//|
    seed = date.year + date.unk8 + date.second + date.hour + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = date.year + date.unk8 + (date.second + date.hour) + (date.day + date.month + date.unk7 + date.minute);
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = (date.unk8 + date.year) + (date.second + date.hour) + ((date.unk7 + date.minute) + (date.day + date.month));
//|
    seed = date.unk8 + date.year + date.second + date.hour + ((date.day + date.month) + (date.unk7 + date.minute));
//|
    seed = date.unk8 + date.year + (date.second + date.hour) + (date.day + date.month + date.unk7 + date.minute);
//}
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    FieldDrawInit();
    FieldSetState(0);
    TexSystemInit(D_00239420);
    njInitPrint(0, 0, 0);
    njPrintSize((s8) D_0023980E);
    func_001F8CF8();
    func_001F9128();
}
