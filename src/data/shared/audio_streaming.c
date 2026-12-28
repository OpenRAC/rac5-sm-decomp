/* Stream selection stores the current bank index in the leading signed word. */
u16 stream_bank_index[] = {
#include "data_inc/D_L01_001F457C.inc"
};

/* Name buffer passed to stream playback when nonempty. */
char atrac_stream_name[256] = {0}; /* D_L01_00208600 */

/* Positive delay counted down after stream setup. */
s32 atrac_start_countdown[1] = {0}; /* D_L01_00208700 */

/* First word holds a future frame for the stream test. */
u32 atrac_frame_threshold[] = {
#include "data_inc/D_L01_00208704.inc"
};

/* Format used when opening level music. */
char level_music_format[7] = {
#include "data_inc/D_L01_002237F0.inc"
};

/* Format used to build the localized audio name. */
char localized_audio_format[12] = {
#include "data_inc/D_L01_002237F8.inc"
};
