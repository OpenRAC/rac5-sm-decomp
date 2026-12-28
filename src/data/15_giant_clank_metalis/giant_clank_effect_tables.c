/* Used in both the burst and streak table setup. */
u32 D_L15_0015BAAC[78] = {
#include "data_inc/D_L15_0015BAAC.inc"
};

/* Shell emitter data used by both preparation calls. */
u32 giant_clank_shell_emitter[85] = {
#include "data_inc/D_L15_0015BD34.inc"
};

/* Beam setup records overlap the start of the burst index table. */
u32 giant_clank_beam_data[64] = {
#include "data_inc/D_L15_0016F840.inc"
};
