/* Stored during setup and used with the respawning player. */
DataAddress multiplayer_respawn_handle[1] = {
#include "data_inc/D_L16_001A2130.inc"
};

/* Sound resolved once and read during respawn updates. */
MatchSoundRef mp_respawn_sound[1] = {0}; /* D_L16_001B831C */
