/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 temporal_reference;
extern s32 picture_coding_type;
extern s32 True_Framenum;
extern s32 Temporal_Reference_Base;
extern s32 True_Framenum_max;
extern s32 Temporal_Reference_GOP_Reset;
extern s32 temporal_reference_wrap;
extern s32 temporal_reference_old;

void _updateTemporalReferenceTackingData(void) {
    if ((picture_coding_type != 3) && (temporal_reference != temporal_reference_old)) {
        if (temporal_reference_wrap != 0) {
            temporal_reference_wrap = 0;
            Temporal_Reference_Base += 0x400;
        }
        if (temporal_reference < temporal_reference_old) {
            if (Temporal_Reference_GOP_Reset == 0) {
                temporal_reference_wrap = 1;
            }
        }
        Temporal_Reference_GOP_Reset = 0;
        temporal_reference_old = temporal_reference;
    }
    True_Framenum = Temporal_Reference_Base + temporal_reference;
    if ((temporal_reference_wrap != 0) && (temporal_reference_old >= temporal_reference)) {
        True_Framenum = (Temporal_Reference_Base + temporal_reference) + 0x400;
    }
    True_Framenum_max = (True_Framenum_max < True_Framenum) ? (True_Framenum) : (True_Framenum_max);
}
