/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

typedef struct SceMpegStrType {
    u64 pattern;
    u64 mask;
} SceMpegStrType;
extern SceMpegStrType _sceMpegStrTypeTable[10];
u64 _sceMpegStrTypeToId(u32 i, u64 v) {
    u64 r;
    u32 sh;

    r = 0;
    sh = 0;
    if (i < 10) {
        switch (_sceMpegStrTypeTable[i].mask) {
        case 0xFFFFFFFFFFULL:
            sh = 0;
            break;
        case 0xFFFF000000ULL:
            sh = 24;
            break;
        case 0xFF00000000ULL:
            sh = 32;
            break;
        }
        do {
            do {
                r = _sceMpegStrTypeTable[i].pattern | (v << sh);
            } while (0);
        } while (0);
    }
    return r;
}
