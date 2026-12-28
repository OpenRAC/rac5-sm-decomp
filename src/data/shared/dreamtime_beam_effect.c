/* First bytes of the preset used to start each beam segment. */
char dreamtime_beam_preset_start[2] = {
#include "data_inc/D_L07_0021BD20.inc"
};

/* Starting a beam uses the leading sound pointer for its voice. */
u32 dreamtime_beam_sound[] = {
#include "data_inc/D_L07_0021BD68.inc"
};
