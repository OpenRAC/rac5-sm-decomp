u32 D_L19_001BEFC4[1] = {0}; /* D_L19_001BEFC4 */

/* First component changes with the tracked objective. */
MpMarkerSize cow_objective_marker_size[1] = {
#include "data_inc/D_L19_001BEFC8.inc"
};

/* Setup resolves the sound and the controller sets its playback limits. */
DataAddress cow_match_controller_sound[1] = {0}; /* D_L19_001BEFD0 */

/* Packed drawing flags used for each enabled view. */
u32 cow_effect_flags[1] = {
#include "data_inc/D_L19_001BEFDC.inc"
};

/* Sound reference resolved during cow setup. */
DataAddress cow_setup_sound[1] = {0}; /* D_L19_001BEFE0 */

/* Setup resolves a sound also read through another pointer type. */
AddressBlock8 cow_secondary_sound[1] = {
#include "data_inc/D_L19_001BEFE4.inc"
};

/* New objects link to the previous head before replacing it. */
DataAddress carried_object_head[1] = {0}; /* D_L19_001BEFEC */

/* First object retained to link back to new entries. */
DataAddress carried_object_tail[1] = {0}; /* D_L19_001BEFF0 */

/* Played when returning a carried object. */
DataAddress carried_object_return_sound[1] = {0}; /* D_L19_001BEFF4 */

/* Played by the carried object message handler. */
DataAddress carried_object_message_sound[1] = {0}; /* D_L19_001BEFF8 */

/* Played when changing the carrier state. */
AddressBlock8 carried_object_state_sound[1] = {
#include "data_inc/D_L19_001BEFFC.inc"
};

/* Trucks insert here on activation and unlink on removal. */
DataAddress truck_list_head[1] = {0}; /* D_L19_001BF01C */

/* Played when entering the state that resets the truck timer. */
DataAddress truck_state_sound[1] = {0}; /* D_L19_001BF020 */

/* Started when the truck has no active sound. */
AddressBlock8 truck_engine_sound[1] = {
#include "data_inc/D_L19_001BF024.inc"
};

/* Packed flags used to create the hit effect system. */
u32 ufo_hit_effect_flags[1] = {
#include "data_inc/D_L19_001BF02C.inc"
};

/* Two halfwords are updated before drawing at the muzzle. */
MpUfoDrawBlock ufo_draw_parameters[1] = {
#include "data_inc/D_L19_001BF030.inc"
};

/* Registered at setup and used to start the beam. */
s32 ufo_beam_type[1] = {
#include "data_inc/D_L19_001BF040.inc"
};

/* Emits particles at the beam hit position. */
s32 ufo_hit_system[1] = {
#include "data_inc/D_L19_001BF044.inc"
};

/* Started with a stored handle and stopped when the flag clears. */
DataAddress ufo_active_sound[1] = {0}; /* D_L19_001BF048 */

/* Read during the drone motion and beam update. */
DataAddress ufo_beam_sound[1] = {0}; /* D_L19_001BF04C */

/* Played without a handle when the flag becomes active. */
DataAddress ufo_start_sound[1] = {0}; /* D_L19_001BF050 */

/* Shown by the objective marker for collecting cows. */
char cow_pickup_hint[15] = {
#include "data_inc/D_L19_001D5E68.inc"
};

u8 D_L19_001D5E77[1] = {0}; /* D_L19_001D5E77 */

/* Shown by the objective marker for the rearranger. */
char cow_rearranger_hint[20] = {
#include "data_inc/D_L19_001D5E78.inc"
};

u32 D_L19_001D5E8C[1] = {0}; /* D_L19_001D5E8C */

/* Shown by the objective marker for moving crates. */
char cow_polarizer_hint[22] = {
#include "data_inc/D_L19_001D5E90.inc"
};

u16 D_L19_001D5EA6[1] = {0}; /* D_L19_001D5EA6 */

/* Shown by the objective marker for delivering a crate. */
char cow_delivery_hint[19] = {
#include "data_inc/D_L19_001D5EA8.inc"
};

u8 D_L19_001D5EBB[5] = {0}; /* D_L19_001D5EBB */

/* Announced when the capture leader changes to blue. */
char cow_blue_lead_message[15] = {
#include "data_inc/D_L19_001D5EC0.inc"
};

u8 D_L19_001D5ECF[1] = {0}; /* D_L19_001D5ECF */

/* Announced when the capture leader changes to red. */
char cow_red_lead_message[14] = {
#include "data_inc/D_L19_001D5ED0.inc"
};

u16 D_L19_001D5EDE[1] = {0}; /* D_L19_001D5EDE */

u8 D_L19_001D6059[7] = {0}; /* D_L19_001D6059 */

/* Passed with the player and cow to the interaction test. */
u32 cow_collision_data[42] = {
#include "data_inc/D_L19_001D6060.inc"
};

/* Jump table of a switch in HandleCarriedObjectMessage. */
u32 switch_handle_carried_object_message[5] = {
#include "data_inc/D_L19_001D6180.inc"
};

u32 D_L19_001D6194[3] = {0}; /* D_L19_001D6194 */

/* Jump table of a switch in SetCarriedObjectState. */
u32 switch_set_carried_object_state_2[7] = {
#include "data_inc/D_L19_001D61A0.inc"
};

u32 D_L19_001D61BC[1] = {0}; /* D_L19_001D61BC */

u16 D_L19_001D61E2[3] = {0}; /* D_L19_001D61E2 */

/* Height radius and gravity for the falling carried object. */
MpDropBlock cow_drop_tuning[1] = {
#include "data_inc/D_L19_001D61E8.inc"
};

/* Distance limits indexed by previous visibility. */
f32 carried_visibility_ranges[2] = {
#include "data_inc/D_L19_001D6208.inc"
};

/* Angle limits indexed by previous visibility. */
MpHitAngles carried_visibility_angles[1] = {
#include "data_inc/D_L19_001D6210.inc"
};
