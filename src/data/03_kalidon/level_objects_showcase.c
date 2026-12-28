/* Offset added to the shard spawn position. */
LocalPointSlot showcase_shard_offset[1] = {
#include "data_inc/D_L03_002214A0.inc"
};

/* Scale applied against the first object axis for shard velocity. */
f32 showcase_shard_speed[1] = {
#include "data_inc/D_L03_002214B8.inc"
};

/* Random spread added to vertical velocity. */
f32 showcase_shard_y_spread[1] = {
#include "data_inc/D_L03_002214BC.inc"
};

/* Random spread added to the z component of velocity. */
f32 showcase_shard_z_spread[1] = {
#include "data_inc/D_L03_002214C0.inc"
};

/* Random spread used to choose shard size. */
f32 showcase_shard_size_spread[1] = {
#include "data_inc/D_L03_002214C4.inc"
};

/* Growth passed to the shard emitter. */
f32 showcase_shard_growth[1] = {
#include "data_inc/D_L03_002214C8.inc"
};

/* First frame parameter passed to the shard emitter. */
f32 showcase_shard_frames_a[1] = {
#include "data_inc/D_L03_002214CC.inc"
};

/* Second frame parameter passed to the shard emitter. */
f32 showcase_shard_frames_b[1] = {
#include "data_inc/D_L03_002214D0.inc"
};

/* Random spread used for shard turn. */
f32 showcase_shard_turn_spread[1] = {
#include "data_inc/D_L03_002214D4.inc"
};

/* Random spread used for shard spin. */
f32 showcase_shard_spin_spread[1] = {0}; /* D_L03_002214D8 */

/* Packed color passed to the shard emitter. */
u32 showcase_shard_color[1] = {
#include "data_inc/D_L03_002214DC.inc"
};

/* Random spread used for the shard rate. */
f32 showcase_shard_rate_spread[1] = {0}; /* D_L03_002214E0 */

/* Loop bound for spawning shards. */
u32 showcase_shard_count[1] = {
#include "data_inc/D_L03_002214E4.inc"
};
