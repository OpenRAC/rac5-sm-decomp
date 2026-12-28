char D_L04_00208300[8] = {
#include "data_inc/D_L04_00208300.inc"
};

/* Bounds the loop over tracked slots and resets on clear. */
u32 metalis_tracked_count[1] = {0}; /* D_L04_0020F584 */

/* Played before the crusher enters its third numbered state. */
DataAddress metalis_crusher_late_sound[1] = {0}; /* D_L04_00221CC4 */

/* First word supplies the earlier sound in the crusher cycle. */
AddressBlock36 metalis_crusher_sound[1] = {
#include "data_inc/D_L04_00221CC8.inc"
};

/* Contact response emits dust through this handle. */
s32 metalis_contact_dust_handle[1] = {
#include "data_inc/D_L04_00221FFC.inc"
};

/* First word supplies the preset played on contact. */
AddressBlock20 metalis_saw_contact_sound[1] = {
#include "data_inc/D_L04_00222000.inc"
};

u32 D_L04_002227E4[6] = {
#include "data_inc/D_L04_002227E4.inc"
};

char metalis_challenge_unlock_resource_strings[132] = {
#include "data_inc/D_L04_0023C694.inc"
};

/* Jump table of a switch. */
u32 switch_update_level04_crane[6] = {
#include "data_inc/D_L04_0023C790.inc"
};

u32 D_L04_0023C7A8[2] = {0}; /* D_L04_0023C7A8 */

u32 D_L04_0023C7B0[6] = {
#include "data_inc/D_L04_0023C7B0.inc"
};

char metalis_crane_resource_strings[133] = {
#include "data_inc/D_L04_0023C803.inc"
};

/* Jump table of a switch in UpdateCrusher. */
u32 switch_update_crusher[5] = {
#include "data_inc/D_L04_0023C900.inc"
};

u32 D_L04_0023C914[1] = {0}; /* D_L04_0023C914 */

/* Starting front point for the segment test. */
Vec3 metalis_segment_front[1] = {
#include "data_inc/D_L04_0023C918.inc"
};

u32 D_L04_0023C924[1] = {0}; /* D_L04_0023C924 */

/* Starting back point for the segment test. */
Vec3 metalis_segment_back[1] = {
#include "data_inc/D_L04_0023C928.inc"
};

u32 D_L04_0023C934[1] = {0}; /* D_L04_0023C934 */

u16 D_L04_0023C956[1] = {0}; /* D_L04_0023C956 */

/* Added to the player position before collision testing. */
Vec3 metalis_player_test_offset[1] = {
#include "data_inc/D_L04_0023C958.inc"
};

u32 D_L04_0023C964[1] = {0}; /* D_L04_0023C964 */

/* First three floats offset the first output from the sampled point. */
f32 metalis_first_point_offset[4] = {
#include "data_inc/D_L04_0023C968.inc"
};

/* Starts with the offset added to the second output. */
CrusherPointOffset metalis_crusher_point_offset[1] = {
#include "data_inc/D_L04_0023C978.inc"
};

/* Help message for attacking torsos in the derby. */
char metalis_attack_torsos_help[19] = {
#include "data_inc/D_L04_0023CA88.inc"
};

u8 D_L04_0023CA9B[5] = {0}; /* D_L04_0023CA9B */

/* Help message for punching with the bot flinger. */
char metalis_flinger_punch_help[20] = {
#include "data_inc/D_L04_0023CAA0.inc"
};

u32 D_L04_0023CAB4[1] = {0}; /* D_L04_0023CAB4 */

/* Help message for blocking with the bot flinger. */
char metalis_flinger_block_help[20] = {
#include "data_inc/D_L04_0023CAB8.inc"
};

u32 D_L04_0023CACC[1] = {0}; /* D_L04_0023CACC */

/* First output offset for the alternate point sampler. */
f32 metalis_alt_first_point_offset[4] = {
#include "data_inc/D_L04_0023CBF8.inc"
};

/* Second output offset for the alternate point sampler. */
f32 metalis_alt_second_point_offset[4] = {
#include "data_inc/D_L04_0023CC08.inc"
};

/* Passed with a callback and a member of the object. */
DoorRegistration metalis_secret_door_registration[1] = {
#include "data_inc/D_L04_0023CC18.inc"
};

/* Initialisation assigns this table to the object state. */
MetalisContactTable metalis_saw_callbacks[1] = {
#include "data_inc/D_L04_0023E408.inc"
};

/* Contact response sets the burst table to this address. */
SawContactDust metalis_saw_contact_dust[1] = {
#include "data_inc/D_L04_0023E420.inc"
};

char D_PAL_L04_00209800[8] = {
#include "data_inc/D_PAL_L04_00209800.inc"
};
