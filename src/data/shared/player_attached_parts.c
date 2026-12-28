/* Selects the attachment matrix for several modes. */
s32 D_L01_001F4704[1] = {
#include "data_inc/D_L01_001F4704.inc"
};

/* Looks up the offset matrix for the secondary attachment. */
s32 secondary_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F4708.inc"
};

/* Selects the fallback matrix for other attachment modes. */
s32 default_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F470C.inc"
};

/* Selects the alternate matrix for two attachment modes. */
s32 D_L01_001F4710[1] = {
#include "data_inc/D_L01_001F4710.inc"
};

/* Primary attachment bone lookup for selected modes. */
u32 multiplayer_primary_bone_key[1] = {
#include "data_inc/D_L16_001A223C.inc"
};

/* Bone used to build the secondary attachment transform. */
u32 multiplayer_secondary_bone_key[1] = {
#include "data_inc/D_L16_001A2240.inc"
};

/* Fallback bone for the primary attachment. */
u32 multiplayer_default_bone_key[1] = {
#include "data_inc/D_L16_001A2244.inc"
};

/* Alternate primary attachment bone selected by mode. */
u32 multiplayer_alternate_bone_key[1] = {
#include "data_inc/D_L16_001A2248.inc"
};
