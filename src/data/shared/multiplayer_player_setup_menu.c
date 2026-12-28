/* Player setup disables this item and the reset routine enables it. */
u8 D_L16_001BBBA0[205] = {
#include "data_inc/D_L16_001BBBA0.inc"
};

/* Player setup clears the enabled field of this item. */
MatchMenuItem D_L16_001BBC88[1] = {
#include "data_inc/D_L16_001BBC88.inc"
};

/* First slot in the rotating preview group. */
u32 mp_skin_preview_head[1] = {0}; /* D_L16_001BC000 */
