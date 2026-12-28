/* Each set bit selects a view for particle drawing. */
u32 g_draw_applyView[1] = {
#include "data_inc/D_01EF0D7C.inc"
};

/* Drawing runs only when this flag is set. */
u8 g_bDoDraw[1] = {
#include "data_inc/D_01EF0D80.inc"
};
