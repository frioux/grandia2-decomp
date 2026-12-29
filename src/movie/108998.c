#include "common.h"
#include "movie_player.h"
#include "slots.h"

/* removes the callbacks and releases the textures */
void MovieShutdownDisplay(void) {
    njSetVSyncFunction(0);
    func_00254E88(0, 0);
    /* matching quirk: the disc tests which movie this is, then does the same either way */
    if (gMovieTable.movies[gMovieIndex].id == gStaffRollMovie) {
        IpPanelUpdate();
    } else {
        IpPanelUpdate();
    }
    func_00258FB8();
}
