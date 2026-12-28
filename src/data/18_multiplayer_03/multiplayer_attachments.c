/* Played as the attachment starts moving along its axis. */
MpSoundRef cannon_attachment_sound[1] = {0}; /* D_L18_001BF240 */

/* Played with the angular speed and stored in the slot. */
MpSoundRef cannon_rotation_sound[1] = {0}; /* D_L18_001BF24C */

/* Local endpoints indexed by attachment slot. */
MpTripleOffsets cannon_attachment_offsets[1] = {
#include "data_inc/D_L18_001D6300.inc"
};

/* Transformed to orient each attachment. */
Vec4 cannon_attachment_axes[3] = {
#include "data_inc/D_L18_001D6328.inc"
};

/* Supplies the horizontal reach while the height changes. */
MpLocalPoint cannon_attachment_reach[1] = {
#include "data_inc/D_L18_001D6358.inc"
};

/* Used with the contact matrix for the target. */
MpLocalPoint cannon_contact_reach[1] = {
#include "data_inc/D_L18_001D6368.inc"
};

/* Used with the slot axes for players and targets. */
MpLocalPoint cannon_slot_reach[1] = {
#include "data_inc/D_L18_001D6378.inc"
};

/* Crossed with the slot axis to rebuild the attachment frame. */
MpPointBlock cannon_attachment_reference[1] = {
#include "data_inc/D_L18_001D64B0.inc"
};
