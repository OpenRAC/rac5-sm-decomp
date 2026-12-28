char D_L18_0019C080[8] = {
#include "data_inc/D_L18_0019C080.inc"
};

/* Copied into the cable piece on activation. */
u8 cable_piece_activation_byte[1] = {
#include "data_inc/D_L18_001BF0C4.inc"
};

u8 D_L18_001BF0C5[3] = {0}; /* D_L18_001BF0C5 */

/* Played through the state slot for a matching record. */
DataAddress cable_piece_slot_sound[1] = {0}; /* D_L18_001BF0C8 */

u32 D_L18_001D47C8[2] = {0}; /* D_L18_001D47C8 */

/* Jump table of a switch in update. */
u32 switch_update_electro_soldier_mp[13] = {
#include "data_inc/D_L18_001D47D0.inc"
};

u32 D_L18_001D4804[3] = {0}; /* D_L18_001D4804 */

char D_L18_001D56A8[120] = {
#include "data_inc/D_L18_001D56A8.inc"
};

char D_L18_001D5A23[133] = {
#include "data_inc/D_L18_001D5A23.inc"
};

/* Jump table of a switch in SetCarriedObjectState. */
u32 switch_set_carried_object_state[5] = {
#include "data_inc/D_L18_001D5B20.inc"
};

u32 D_L18_001D5B34[1] = {0}; /* D_L18_001D5B34 */

/* Shown to both players when red captures a node. */
char red_node_capture_message[18] = {
#include "data_inc/D_L18_001D5F00.inc"
};

u16 D_L18_001D5F12[3] = {0}; /* D_L18_001D5F12 */

/* Shown to both players when blue captures a node. */
char blue_node_capture_message[19] = {
#include "data_inc/D_L18_001D5F18.inc"
};

u8 D_L18_001D5F2B[5] = {0}; /* D_L18_001D5F2B */

/* Selected by the linked player byte with the first entry as fallback. */
f32 capture_node_team_values[2] = {
#include "data_inc/D_L18_001D5F50.inc"
};

/* Limits the rate of approach while the node turns. */
SpawnerSpring capture_node_spring[1] = {
#include "data_inc/D_L18_001D5F58.inc"
};

u8 D_L18_001D622B[5] = {0}; /* D_L18_001D622B */

/* Jump table of a switch in UpdateAttachmentSequence. */
u32 switch_update_attachment_sequence[7] = {
#include "data_inc/D_L18_001D6230.inc"
};

u32 D_L18_001D624C[1] = {0}; /* D_L18_001D624C */

/* Jump table of a switch in update. */
u32 switch_update_shock_soldier_mp[16] = {
#include "data_inc/D_L18_001D8900.inc"
};

/* Jump table of a switch in SetGroupEnemyState. */
u32 switch_set_group_enemy_state_6[9] = {
#include "data_inc/D_L18_001D8940.inc"
};

u32 D_L18_001D8964[1] = {0}; /* D_L18_001D8964 */

/* Second impulse parameter indexed by variant. */
MpImpulseScales shock_soldier_variant_impulses[1] = {
#include "data_inc/D_L18_001D8A78.inc"
};

char D_L18_001D8FE8[120] = {
#include "data_inc/D_L18_001D8FE8.inc"
};

char D_L18_001D92F0[120] = {
#include "data_inc/D_L18_001D92F0.inc"
};

char D_PAL_L18_0019D480[8] = {
#include "data_inc/D_PAL_L18_0019D480.inc"
};

u32 D_PAL_L18_001C2BE8[1] = {
#include "data_inc/D_PAL_L18_001C2BE8.inc"
};

char D_PAL_L18_001C2BEC[140] = {
#include "data_inc/D_PAL_L18_001C2BEC.inc"
};
