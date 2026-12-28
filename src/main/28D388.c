/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 temporal_reference;
extern s32 picture_coding_type;
extern s32 D_003F8DF8;
extern s32 Temporal_Reference_Base;
extern s32 True_Framenum_max;
extern s32 Temporal_Reference_GOP_Reset;
extern s32 D_003F952C;
extern s32 D_003F9530;

void _updateTemporalReferenceTackingData(void) {
    if ((picture_coding_type != 3) && (temporal_reference != D_003F9530)) {
        if (D_003F952C != 0) {
            D_003F952C = 0;
            Temporal_Reference_Base += 0x400;
        }
        if (temporal_reference < D_003F9530) {
            if (Temporal_Reference_GOP_Reset == 0) {
                D_003F952C = 1;
            }
        }
        Temporal_Reference_GOP_Reset = 0;
        D_003F9530 = temporal_reference;
    }
    D_003F8DF8 = Temporal_Reference_Base + temporal_reference;
    if ((D_003F952C != 0) && (D_003F9530 >= temporal_reference)) {
        D_003F8DF8 = (Temporal_Reference_Base + temporal_reference) + 0x400;
    }
    True_Framenum_max = (True_Framenum_max < D_003F8DF8) ? (D_003F8DF8) : (True_Framenum_max);
}
