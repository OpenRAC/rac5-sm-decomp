/* Movie opening calls this function for selected audio tracks. */
u32 bink_open_sound[1] = {0}; /* D_01EFAF7C */

/* Successful sound opens increment this count which limits driver changes. */
s32 bink_open_sound_count[1] = {0}; /* D_01EFAF80 */

/* Movie opening consumes this optional playback rate. */
s32 bink_rate_override[1] = {
#include "data_inc/D_01EFAF8C.inc"
};

/* Movie opening consumes this optional buffer size. */
s32 bink_io_size_override[1] = {
#include "data_inc/D_01EFAF90.inc"
};

/* Movie opening consumes this optional simulation setting. */
s32 bink_simulate_override[1] = {
#include "data_inc/D_01EFAF94.inc"
};

/* Selects how many requested audio track identifiers to match. */
u32 bink_track_count[1] = {
#include "data_inc/D_01EFAF98.inc"
};

/* Movie opening compares requested identifiers with the available tracks. */
s32 bink_track_ids[8] = {0}; /* D_01EFAFA0 */

/* Movie opening consumes and clears the leading file open callback. */
BinkIoOverride bink_io_override[1] = {0}; /* D_01EFAFC0 */
