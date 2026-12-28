/* Multiplies the tile size when locating the view on the grid. */
f32 mp_water_grid_scale[1] = {
#include "data_inc/D_L16_001BE3B4.inc"
};

/* Base horizontal size of a water tile. */
f32 mp_water_tile_size[1] = {
#include "data_inc/D_L16_001BE3B8.inc"
};

/* Accumulated elapsed time used to animate water height. */
f32 mp_water_wave_time[1] = {0}; /* D_L16_001BE3BC */

/* Supplies the first components of the three water axes. */
DataVectorSlot water_wave_axis_x[1] = {
#include "data_inc/D_L16_001D8EC8.inc"
};

/* Supplies the vertical components of the three water axes. */
DataVectorSlot water_wave_axis_y[1] = {
#include "data_inc/D_L16_001D8ED8.inc"
};

/* Supplies the depth components of the three water axes. */
DataVectorSlot water_wave_axis_z[1] = {
#include "data_inc/D_L16_001D8EE8.inc"
};
