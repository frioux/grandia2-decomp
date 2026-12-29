/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

extern char D_003FFEA8[];
extern void _sceMpegError(char *);
extern char D_003FFED8[];
extern char D_003FFEF0[];
extern char D_003FFF28[];

void _sequenceScalableExtension(void) {
    _sceMpegError(D_003FFEA8);
}

void _unknownExtension(void) {
    _sceMpegError(D_003FFED8);
}

void _pictureSpatialScalableExtension(void) {
    _sceMpegError(D_003FFEF0);
}

void _pictureTemporalScalableExtension(void) {
    _sceMpegError(D_003FFF28);
}
