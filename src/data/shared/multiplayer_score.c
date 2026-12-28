/* Score added at the player index minus one. */
s32 mp_player_scores[3] = {
#include "data_inc/D_L16_001B8310.inc"
};

/* Lookup keys for kill messages. */
s32 mp_kill_keys[24] = {
#include "data_inc/D_L16_001B83A0.inc"
};

/* Default text identifiers indexed by the matched kill key. */
s32 mp_kill_text_ids[24] = {
#include "data_inc/D_L16_001B8400.inc"
};

/* Optional lookup pointers used with the scoring player index. */
MatchKillLookup mp_kill_lookups[24] = {
#include "data_inc/D_L16_001B8460.inc"
};

/* Selects a player lookup instead of the default kill text. */
u8 mp_kill_use_lookup[24] = {
#include "data_inc/D_L16_001B84C0.inc"
};
