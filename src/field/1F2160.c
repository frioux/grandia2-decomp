#include "common.h"

/* brings three angles in degrees into -180..180 */
void OccWrapDegrees3(f32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (angles[i] > 0.0f) {
            while (angles[i] > 180.0f) {
                angles[i] -= 360.0f;
            }
        } else {
            while (angles[i] < -180.0f) {
                angles[i] += 360.0f;
            }
        }
    }
}
