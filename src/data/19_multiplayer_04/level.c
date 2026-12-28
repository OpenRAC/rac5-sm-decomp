char D_L19_0019BD80[8] = {
#include "data_inc/D_L19_0019BD80.inc"
};

u8 D_L19_001BED3C[1] = {0}; /* D_L19_001BED3C */

u8 D_L19_001BED3D[3] = {0}; /* D_L19_001BED3D */

u32 D_L19_001BF59C[1] = {0}; /* D_L19_001BF59C */

char D_L19_001D3702[134] = {
#include "data_inc/D_L19_001D3702.inc"
};

u32 D_L19_001D466C[1] = {0}; /* D_L19_001D466C */

/* Smooths the gain used to steer the follower. */
MotionSpring follower_gain_spring[1] = {
#include "data_inc/D_L19_001D4670.inc"
};

u32 D_L19_001D467C[1] = {0}; /* D_L19_001D467C */

/* Controls angular steering with stiffness scaled by gain. */
MotionSpring follower_turn_spring[1] = {
#include "data_inc/D_L19_001D4680.inc"
};

u32 D_L19_001D468C[1] = {0}; /* D_L19_001D468C */

/* Coefficients and limit for following the owner orientation. */
MpFacingSpring follower_orientation_spring[1] = {
#include "data_inc/D_L19_001D4888.inc"
};

/* Jump table of a switch in MonsterRamMP_update. */
u32 switch_monster_ram_mp_update[19] = {
#include "data_inc/D_L19_001D5840.inc"
};

u32 D_L19_001D588C[1] = {0}; /* D_L19_001D588C */

/* Jump table of a switch in ChangeCreatureState. */
u32 switch_change_creature_state_2[22] = {
#include "data_inc/D_L19_001D5890.inc"
};

/* Animation indices and blend used by the ram death sequence. */
MpRamBlock ram_death_steps[1] = {
#include "data_inc/D_L19_001D59F0.inc"
};

char D_L19_001D5F25[131] = {
#include "data_inc/D_L19_001D5F25.inc"
};

u32 D_L19_001D6018[2] = {0}; /* D_L19_001D6018 */

/* Jump table of a switch in SetActorState. */
u32 switch_set_actor_state_3[5] = {
#include "data_inc/D_L19_001D6020.inc"
};

u32 D_L19_001D6034[1] = {0}; /* D_L19_001D6034 */

u8 D_L19_001D64AF[1] = {0}; /* D_L19_001D64AF */

/* Indexed in steps of three words. */
MatchVectorTableBlock mp_indexed_vector_block_l19[1] = {
#include "data_inc/D_L19_001D64B0.inc"
};

u8 D_L19_001D65E3[5] = {0}; /* D_L19_001D65E3 */

/* Transformed to locate the beam muzzle. */
VectorSlot drone_muzzle_offset[1] = {
#include "data_inc/D_L19_001D65E8.inc"
};

/* Used with the muzzle and endpoint when firing. */
MpDroneBeam drone_beam_parameters[1] = {
#include "data_inc/D_L19_001D65F8.inc"
};

u32 D_L19_001D660C[1] = {0}; /* D_L19_001D660C */

/* Stored in the patrol state during initialization. */
u32 patrol_initial_data[42] = {
#include "data_inc/D_L19_001D6610.inc"
};

char D_L19_001D86C0[120] = {
#include "data_inc/D_L19_001D86C0.inc"
};

char D_L19_001D88F0[120] = {
#include "data_inc/D_L19_001D88F0.inc"
};

char D_PAL_L19_0019D200[8] = {
#include "data_inc/D_PAL_L19_0019D200.inc"
};
