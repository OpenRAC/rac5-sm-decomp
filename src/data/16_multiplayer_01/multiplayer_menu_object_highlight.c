/* Added to the selected object position. */
Vec3 mp_grid_marker_offset[1] = {
#include "data_inc/D_L16_001BE070.inc"
};

/* Used for both dimensions of the selectable marker. */
f32 mp_grid_marker_size[1] = {
#include "data_inc/D_L16_001BE07C.inc"
};

/* First word supplies the packed marker identifier. */
u32 mp_grid_marker_id[5] = {
#include "data_inc/D_L16_001BE080.inc"
};

/* Four words copied to ordinary grid cells. */
s32 mp_grid_default_value[4] = {
#include "data_inc/D_L16_001D69C0.inc"
};

/* Four words copied to the first three cells of the first column. */
s32 mp_grid_column_value[4] = {
#include "data_inc/D_L16_001D69D0.inc"
};
