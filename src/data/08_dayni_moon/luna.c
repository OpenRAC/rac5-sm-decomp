/* Movie handle passed with boss state callbacks for the third slot. */
s32 luna_movie_three[1] = {0}; /* D_L08_00251BD0 */

/* Movie handle passed with boss state callbacks for the fourth slot. */
s32 luna_movie_four[1] = {0}; /* D_L08_00251BD4 */

/* Movie handle passed with boss state callbacks for the first slot. */
s32 luna_movie_one[1] = {0}; /* D_L08_00251BD8 */

/* Fight start uses this movie handle with completion callbacks. */
s32 luna_intro_movie[1] = {0}; /* D_L08_00251BDC */

/* Boss activation initializes the trail setup used at the joint. */
u32 luna_trail_setup[105] = {
#include "data_inc/D_L08_00251BE0.inc"
};

/* Bomb update uses the leading identifier for smoke emission. */
s32 luna_bomb_smoke_handle[14] = {
#include "data_inc/D_L08_00251D84.inc"
};

u32 D_L08_0025288C[1] = {0}; /* D_L08_0025288C */

AnimatedPieceShape animated_piece_collision_shape[1] = {
#include "data_inc/D_L08_00252890.inc"
};

AnimatedPieceShapes animated_piece_shapes[1] = {
#include "data_inc/D_L08_002528B8.inc"
};

/* The relocated shape list follows the slot read by the generic ray test. */
AnimatedPieceModel animated_piece_model[1] = {
#include "data_inc/D_L08_002528C0.inc"
};

u32 D_L08_002528F4[1] = {0}; /* D_L08_002528F4 */

AnimatedPieceClass animated_piece_runtime_class[1] = {
#include "data_inc/D_L08_002528F8.inc"
};

u32 D_L08_0025291C[14] = {
#include "data_inc/D_L08_0025291C.inc"
};

char D_L08_0026F4E0[120] = {
#include "data_inc/D_L08_0026F4E0.inc"
};

/* Boss orbits this center and falling objects use its height. */
Vec3 luna_arena_center[1] = {
#include "data_inc/D_L08_0026F558.inc"
};

/* Pickup placement tests horizontal distance against this radius. */
f32 luna_arena_radius[1] = {
#include "data_inc/D_L08_0026F564.inc"
};

char D_L08_0026F5E8[40] = {
#include "data_inc/D_L08_0026F5E8.inc"
};

/* Jump table of a switch in UpdateLunaBoss. */
u32 switch_update_luna_boss[11] = {
#include "data_inc/D_L08_0026F610.inc"
};

/* Jump table of a switch in UpdateLunaBossClosingPhase. */
u32 switch_update_luna_boss_closing_phase[5] = {
#include "data_inc/D_L08_0026F650.inc"
};

/* Joint indices used to draw boss attachments. */
s32 luna_attachment_joints[4] = {
#include "data_inc/D_L08_0026F760.inc"
};

/* Timer decreases by elapsed time divided by the selected duration. */
f32 luna_timer_divisors[2] = {
#include "data_inc/D_L08_0026F770.inc"
};

/* Dash update measures facing with these turn settings. */
f32 luna_dash_turn[4] = {
#include "data_inc/D_L08_0026F778.inc"
};

/* Turn settings used to test alignment before the dash. */
f32 luna_dash_alignment[4] = {
#include "data_inc/D_L08_0026F788.inc"
};

u32 D_L08_0026F7A4[1] = {0}; /* D_L08_0026F7A4 */

/* Smooths the speed toward the dash target. */
MotionSpring luna_dash_speed_spring[1] = {
#include "data_inc/D_L08_0026F7A8.inc"
};

u32 D_L08_0026F7B4[1] = {0}; /* D_L08_0026F7B4 */

/* Damage selected by difficulty when the dash hits. */
f32 luna_dash_damage[2] = {
#include "data_inc/D_L08_0026F7B8.inc"
};

/* Lower corner for the dash containment test. */
Vec3 luna_dash_box_low[1] = {
#include "data_inc/D_L08_0026F7C0.inc"
};

u32 D_L08_0026F7CC[1] = {0}; /* D_L08_0026F7CC */

/* Upper corner for the dash containment test. */
Vec3 luna_dash_box_high[1] = {
#include "data_inc/D_L08_0026F7D0.inc"
};

/* Smooths the turn toward the player. */
MotionSpring luna_orbit_turn_spring[1] = {
#include "data_inc/D_L08_0026F830.inc"
};

u32 D_L08_0026F83C[1] = {0}; /* D_L08_0026F83C */

/* Smooths the orbit radius using the drift rate. */
MotionSpring luna_orbit_radius_spring[1] = {
#include "data_inc/D_L08_0026F840.inc"
};

u32 D_L08_0026F84C[1] = {0}; /* D_L08_0026F84C */

/* Eight signatures resolved into sound pointers. */
s32 luna_sound_keys[8] = {
#include "data_inc/D_L08_0026F850.inc"
};

/* Tilt angle for each orbit at activation. */
f32 luna_orbit_tilts[3] = {
#include "data_inc/D_L08_0026F870.inc"
};

u32 D_L08_0026F87C[1] = {0}; /* D_L08_0026F87C */

/* Radius for each orbit at activation. */
f32 luna_orbit_radii[3] = {
#include "data_inc/D_L08_0026F880.inc"
};

u32 D_L08_0026F88C[1] = {0}; /* D_L08_0026F88C */

/* Divided by the time step to advance the spiral. */
f32 luna_spiral_duration[1] = {
#include "data_inc/D_L08_0026F9B8.inc"
};

u32 D_L08_0026F9BC[1] = {0}; /* D_L08_0026F9BC */

/* Bomb proximity damage selected by difficulty. */
u32 luna_bomb_damage[32] = {
#include "data_inc/D_L08_0026FA38.inc"
};

/* Allocation label used for the corn animation resource. */
char corn_allocation_label[16] = {
#include "data_inc/D_L08_00278510.inc"
};

/* Each corn model has an index and transform with a separately addressed scale. */
CornTransform corn_transforms[8] = {
#include "data_inc/D_L08_00278520.inc"
};

/* Shared descriptor assigned while loading corn models. */
u32 corn_model_descriptor[10] = {
#include "data_inc/D_L08_00278700.inc"
};

/* Pool slots selected by the corn model setup loop. */
CornPoolSlot corn_pool_slots[2] = {
#include "data_inc/D_L08_00278728.inc"
};

/* Settings used to initialize the first corn pool. */
u32 corn_first_pool_settings[10] = {
#include "data_inc/D_L08_00278748.inc"
};

/* Settings used to initialize the second corn pool. */
u32 corn_second_pool_settings[10] = {
#include "data_inc/D_L08_00278770.inc"
};
