#include "common.h"
#include "field_vec.h"













void VecCopyPartyModel(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}
