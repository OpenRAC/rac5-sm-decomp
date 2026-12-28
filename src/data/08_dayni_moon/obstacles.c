/* Effect handle used when updating a falling marker. */
s32 falling_marker_emitter[1] = {
#include "data_inc/D_L08_00251BCC.inc"
};

/* Landing starts a splash with this handle. */
DataAddress falling_object_splash_emitter[1] = {
#include "data_inc/D_L08_00251DCC.inc"
};

/* Landing starts a ring with this handle. */
DataAddress falling_object_ring_emitter[1] = {
#include "data_inc/D_L08_00251DD0.inc"
};

/* Landing uses the sound referenced at the start. */
u32 falling_object_sound[10] = {
#include "data_inc/D_L08_00251DD4.inc"
};

/* Thresher checks the state of this linked object. */
DataAddress thresher_linked_object[1] = {0}; /* D_L08_00252744 */

/* Leading pointer supplies four playback parameters. */
AddressBlock36 thresher_pair_sound[1] = {
#include "data_inc/D_L08_00252748.inc"
};

/* Marker update copies this vector into both proximity queries. */
VectorSlot falling_marker_query_vector[1] = {
#include "data_inc/D_L08_0026F640.inc"
};

/* Height spring uses stiffness damping and a speed limit. */
MotionSpring falling_marker_spring[1] = {
#include "data_inc/D_L08_0026F7E0.inc"
};

u32 D_L08_0026F7EC[1] = {0}; /* D_L08_0026F7EC */

/* Marker update selects damage by difficulty slot. */
f32 falling_marker_damage[2] = {
#include "data_inc/D_L08_0026F7F0.inc"
};

/* Falling object damage selected by difficulty. */
f32 dayni_falling_damage[2] = {
#include "data_inc/D_L08_00270340.inc"
};

/* Initialization stores this address at the start of the cleared record. */
DayniObjectHooks obstacle_flame_jets_state_hooks[1] = {
#include "data_inc/D_L08_00272238.inc"
};

u8 D_L08_00272391[7] = {0}; /* D_L08_00272391 */

/* First word of the state receives this address. */
DayniObjectHooksText obstacle_hay_state_hooks[1] = {
#include "data_inc/D_L08_00272398.inc"
};

/* Initialization stores this address in the link field. */
DayniObjectHooks obstacle_thresher_state_hooks[1] = {
#include "data_inc/D_L08_002725C0.inc"
};

u8 D_L08_0027271D[3] = {0}; /* D_L08_0027271D */

/* Base activation transforms this local position. */
u32 thresher_base_offset[4] = {
#include "data_inc/D_L08_00272720.inc"
};

/* Base activation stores this address in the first record field. */
u32 thresher_base_record[36] = {
#include "data_inc/D_L08_00272730.inc"
};

/* Jump table of a switch in UpdateThresherA. */
u32 switch_update_thresher_a[6] = {
#include "data_inc/D_L08_00276C80.inc"
};

u16 D_L08_00276CDA[3] = {0}; /* D_L08_00276CDA */

/* Local position transformed for the linked blade. */
f32 thresher_a_blade_offset[4] = {
#include "data_inc/D_L08_00276CE0.inc"
};

/* Lower corner of the local damage box. */
f32 thresher_a_box_low[4] = {
#include "data_inc/D_L08_00276CF0.inc"
};

/* Start of the upper corner of the local damage box. */
char thresher_a_box_high_start[5] = {
#include "data_inc/D_L08_00276D00.inc"
};

char D_L08_00276D05[131] = {
#include "data_inc/D_L08_00276D05.inc"
};

/* Local position transformed for the first linked object. */
f32 thresher_b_first_offset[4] = {
#include "data_inc/D_L08_00276E00.inc"
};

/* Local position transformed for the second linked object. */
f32 thresher_b_second_offset[4] = {
#include "data_inc/D_L08_00276E10.inc"
};

/* Lower corner of the local damage box. */
f32 thresher_b_box_low[4] = {
#include "data_inc/D_L08_00276E20.inc"
};

/* Start of the upper corner of the local damage box. */
char thresher_b_box_high_start[5] = {
#include "data_inc/D_L08_00276E30.inc"
};

char D_L08_00276E35[131] = {
#include "data_inc/D_L08_00276E35.inc"
};
