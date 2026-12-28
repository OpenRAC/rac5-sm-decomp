/* Speed interpolated during activation and copied into platform state. */
f32 sinking_platform_speed[1] = {0}; /* D_L03_0022138C */

/* Vertical offset added to the platform position. */
f32 sinking_platform_height_offset[1] = {
#include "data_inc/D_L03_00221390.inc"
};

/* Accumulator cleared on activation and advanced during the update. */
f32 sinking_platform_progress[1] = {0}; /* D_L03_00221394 */

/* Flag cleared after triggering the view change. */
u8 sinking_platform_view_pending[1] = {0}; /* D_L03_00221398 */

u8 D_L03_00221399[7] = {0}; /* D_L03_00221399 */

/* First matrix passed to the platform view routine. */
Matrix sinking_platform_first_matrix[1] = {
#include "data_inc/D_L03_002213A0.inc"
};

/* Alternate matrix passed to the platform view routine. */
Matrix sinking_platform_second_matrix[1] = {
#include "data_inc/D_L03_002213E0.inc"
};

/* Index used to interpolate platform speed. */
u32 sinking_platform_speed_index[1] = {0}; /* D_L03_00221420 */

/* Selects how the anchor height changes. */
u8 sinking_platform_rise_mode[1] = {
#include "data_inc/D_L03_00221424.inc"
};

u8 D_L03_00221425[3] = {0}; /* D_L03_00221425 */

/* Sound played through the hum voice slot. */
u32 sinking_platform_hum_sound[1] = {0}; /* D_L03_00221428 */

/* Sound played through the alarm voice slot. */
u32 sinking_platform_alarm_sound[1] = {0}; /* D_L03_0022142C */

/* Sound played without a saved voice slot. */
u32 sinking_platform_event_sound[1] = {0}; /* D_L03_00221430 */

/* Offset added to the shard spawn position. */
VectorSlot showcase_shard_offset[1] = {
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

/* Key used to resolve the showcase break sound. */
u32 kalidon_showcase_sound_signature[1] = {
#include "data_inc/D_L03_002214E8.inc"
};

u32 D_L03_0023D940[12] = {
#include "data_inc/D_L03_0023D940.inc"
};

/* Jump table of a switch in UpdateSinkingPlatform. */
u32 switch_update_sinking_platform[10] = {
#include "data_inc/D_L03_0023D970.inc"
};

u8 D_L03_0023DC85[3] = {0}; /* D_L03_0023DC85 */

/* Vertical thresholds indexed by platform stage. */
f32 kalidon_platform_stage_heights[4] = {
#include "data_inc/D_L03_0023DC88.inc"
};

/* Vertical thresholds for the first two waves. */
f32 kalidon_platform_wave_heights[2] = {
#include "data_inc/D_L03_0023DC98.inc"
};

/* First three floats replace the player position. */
f32 kalidon_platform_player_position[4] = {
#include "data_inc/D_L03_0023DCA0.inc"
};

/* Supplies the horizontal components of the output vector. */
HorizontalOffset kalidon_platform_horizontal_offset[1] = {
#include "data_inc/D_L03_0023DCB0.inc"
};

/* Speed and lifetime are sampled between the stored bounds. */
PlatformTrail kalidon_platform_trail[1] = {
#include "data_inc/D_L03_0023DCB8.inc"
};

u32 D_L03_0023DCF4[1] = {0}; /* D_L03_0023DCF4 */

/* Stored on the spawned piece for its motion update. */
PieceMotion kalidon_platform_piece_motion[1] = {
#include "data_inc/D_L03_0023DCF8.inc"
};

/* Ranges for the launch vector scale and the size and duration of the piece. */
DebrisLaunch kalidon_platform_piece_launch[1] = {
#include "data_inc/D_L03_0023DD10.inc"
};

/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_platform_piece_ids[4] = {
#include "data_inc/D_L03_0023DD28.inc"
};

/* Crew indices for checking which object supports the player. */
PlatformSupportIndices kalidon_platform_support_indices[1] = {
#include "data_inc/D_L03_0023DD38.inc"
};

char kalidon_sinking_platform_resource_strings[123] = {
#include "data_inc/D_L03_0023E425.inc"
};
