/* Assigned to the particle color pointer. */
u32 thruster_particle_color_data[10] = {
#include "data_inc/D_L17_001C8328.inc"
};

/* Transformed into the particle position. */
MpLocalPoint thruster_particle_origin[1] = {
#include "data_inc/D_L17_001C8350.inc"
};

/* Local offsets indexed by thruster side. */
Vec3 thruster_side_offsets[2] = {
#include "data_inc/D_L17_001C8360.inc"
};

/* Particle size selected by side. */
MpThrusterSizes thruster_side_sizes[1] = {
#include "data_inc/D_L17_001C8378.inc"
};
