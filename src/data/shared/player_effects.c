/* Jet drawing receives this settings block for both phases. */
PlayerJetSettings player_jet_settings[1] = {
#include "data_inc/D_L01_001F4840.inc"
};

/* Jet setup resolves this sound for positional playback at the player. */
ResolvedSoundSlot player_jet_sound[1] = {0}; /* D_L01_001F48A4 */

/* The leading vector is added to the player position for the jet effect. */
PlayerJetOffset player_jet_offset[1] = {
#include "data_inc/D_L01_001F48A8.inc"
};

/* Joint index for each foot contact mark. */
s32 ratchet_contact_joints[2] = {
#include "data_inc/D_L01_002255A0.inc"
};

/* Scales the forward vector for each contact mark. */
ContactMarkData ratchet_contact_forward_scales[1] = {
#include "data_inc/D_L01_002255A8.inc"
};
