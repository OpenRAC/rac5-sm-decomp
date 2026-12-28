/* Beam settings indexed by segment with a width in the second record. */
MpBeamConfig mega_cannon_beam_configs[2] = {
#include "data_inc/D_L18_001BF278.inc"
};

/* Fourth handle replaces the second for the shot variant. */
MpBeamHandles mega_cannon_beam_handles[1] = {
#include "data_inc/D_L18_001BF380.inc"
};

/* Adjusts gun direction using the stored spin. */
MpSpringBlock mega_cannon_aim_spring[1] = {
#include "data_inc/D_L18_001D65F8.inc"
};
