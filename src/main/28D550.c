/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern s32 load_intra_quantizer_matrix;
extern s32 load_non_intra_quantizer_matrix;

u32 _getBits(s32);
void _quantMatrixExtension(void);
void _sceMpegError(s32);
void _sceMpegIpuCmd(u32);
void _sceMpegIpuWait(void);
extern u8 _sceMpegLoadChromaIntraQmStr[];
extern u8 _sceMpegLoadChromaNonIntraQmStr[];
void _quantMatrixExtension(void) {
    s32 *p;

    p = &load_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x50000000);
        _sceMpegIpuWait();
    }
    p = &load_non_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x58000000);
        _sceMpegIpuWait();
    }
    if (_getBits(1) != 0) {
        _sceMpegError(_sceMpegLoadChromaIntraQmStr);
    }
    if (_getBits(1) != 0) {
        _sceMpegError(_sceMpegLoadChromaNonIntraQmStr);
    }
}
