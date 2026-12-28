/* Used to emit sparks during the attack. */
s32 smasher_bot_spark_handle[1] = {
#include "data_inc/D_L04_0022244C.inc"
};

/* Used for the debris burst. */
s32 smasher_bot_debris_handle[1] = {
#include "data_inc/D_L04_00222450.inc"
};

/* Debris descriptor points to this preset. */
u32 smasher_debris_preset[14] = {
#include "data_inc/D_L04_002407F8.inc"
};

/* Movement helpers use this record beginning with maximum speed. */
u32 smasher_motion_settings[12] = {
#include "data_inc/D_L04_00240830.inc"
};

/* Debris descriptor points to this basis matrix. */
Matrix smasher_debris_basis[1] = {
#include "data_inc/D_L04_00240860.inc"
};

/* Attack state selects timing offset radius strength and spark count. */
SmasherAttack smasher_attacks[3] = {
#include "data_inc/D_L04_002408A0.inc"
};
