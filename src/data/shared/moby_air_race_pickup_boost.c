/* Horizontal grid coordinate indexed by vertex. */
f32 boost_pickup_vertex_x[60] = {
#include "data_inc/D_L22_00166168.inc"
};

/* Second grid coordinate indexed by vertex. */
f32 boost_pickup_vertex_y[60] = {
#include "data_inc/D_L22_00166258.inc"
};

/* Cached vertex buffers indexed by pickup instance. */
RaceBufferList boost_pickup_vertex_buffers[1] = {0}; /* D_L22_00166348 */

/* Frame interval used to wrap the boost timer. */
RaceBoostTuning boost_pickup_tuning[1] = {
#include "data_inc/D_L22_001663F0.inc"
};

/* Source path for boost buffer allocations. */
char boost_pickup_allocation_path[48] = {
#include "data_inc/D_L22_00178998.inc"
};
