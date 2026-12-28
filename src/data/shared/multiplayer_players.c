/* The exposure meter plays this final sound once. */
ResolvedSoundSlot exposure_final_sound[1] = {0}; /* D_L01_001F462C */

/* Flags set and cleared by player slot. */
u8 multiplayer_reset_slots[7] = {
#include "data_inc/D_L16_001A2118.inc"
};
