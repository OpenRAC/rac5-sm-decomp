/* Class table cached from the first turret. */
DataAddress enemy_turret_classes[1] = {0}; /* D_L19_001BEB54 */

/* Sound pointer resolved by turret setup. */
AddressBlock12 enemy_turret_sound[1] = {
#include "data_inc/D_L19_001BEB58.inc"
};

/* Packed drawing flags for the effect near a target. */
u32 target_effect_flags[1] = {
#include "data_inc/D_L19_001BF004.inc"
};

/* Played on every target hit. */
DataAddress target_hit_sound[1] = {0}; /* D_L19_001BF008 */

/* Played when no hits remain. */
DataAddress target_final_hit_sound[1] = {0}; /* D_L19_001BF00C */

/* Played while hits remain. */
AddressBlock12 target_partial_hit_sound[1] = {
#include "data_inc/D_L19_001BF010.inc"
};

/* Weights the object axes to position the held matrix. */
Vec3 turret_held_offset[1] = {
#include "data_inc/D_L19_001D4660.inc"
};

/* Transformed before copying the first matrix axis. */
Vec4 mp_turret_transform_vector[1] = {
#include "data_inc/D_L19_001D4690.inc"
};

/* Assigned to the smoke descriptor before emission. */
u32 turret_smoke_shape[10] = {
#include "data_inc/D_L19_001D46A0.inc"
};

/* Local point transformed into the smoke position. */
VectorSlot turret_smoke_position[1] = {
#include "data_inc/D_L19_001D46C8.inc"
};

/* Offsets transformed for each damage emitter. */
Vec3 turret_damage_offsets[2] = {
#include "data_inc/D_L19_001D46D8.inc"
};

/* Emission speed selected by emitter index. */
MpDamageSpeeds turret_damage_speeds[1] = {
#include "data_inc/D_L19_001D46F0.inc"
};

u16 D_L19_001D4852[3] = {0}; /* D_L19_001D4852 */

/* Shot origin when the side flag is set. */
Vec4 turret_alternate_muzzle[1] = {
#include "data_inc/D_L19_001D4858.inc"
};

/* Shot origin when the side flag is clear. */
Vec4 turret_default_muzzle[1] = {
#include "data_inc/D_L19_001D4868.inc"
};

/* Transformed into the aiming origin. */
Vec4 turret_aim_origin[1] = {
#include "data_inc/D_L19_001D4878.inc"
};

u8 D_L19_001D6339[7] = {0}; /* D_L19_001D6339 */

/* Added to the object position for the first output. */
Vec3 target_first_offset[1] = {
#include "data_inc/D_L19_001D6340.inc"
};

u32 D_L19_001D634C[1] = {0}; /* D_L19_001D634C */

/* Added to the object position for the second output. */
Vec3 target_second_offset[1] = {
#include "data_inc/D_L19_001D6350.inc"
};

u32 D_L19_001D635C[1] = {0}; /* D_L19_001D635C */

/* Effect parameter selected by the target state byte. */
s32 target_effect_variants[4] = {
#include "data_inc/D_L19_001D6360.inc"
};

/* Transformed before subtracting the target position. */
PositionBlock target_distance_point[1] = {
#include "data_inc/D_L19_001D6370.inc"
};
