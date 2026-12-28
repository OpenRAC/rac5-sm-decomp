/* Played at the source when the object breaks. */
SoundPointer dreamtime_break_sound[1] = {0}; /* D_L07_0021B9CC */

/* Piece kinds and offsets used for the tall model. */
BreakPiece tall_breakable_pieces[4] = {
#include "data_inc/D_L07_00234AD0.inc"
};

/* Piece kinds and offsets used for the small model. */
BreakPiece small_breakable_pieces[4] = {
#include "data_inc/D_L07_00234B10.inc"
};

/* Object kinds used to create pieces after a hit. */
s32 dreamtime_hit_piece_kinds[3] = {
#include "data_inc/D_L07_002399E8.inc"
};

/* Stored on pieces spawned by a hit. */
u32 dreamtime_hit_piece_motion[6] = {
#include "data_inc/D_L07_002399F8.inc"
};

/* Leading launch ranges used for pieces spawned by a hit. */
LaunchBlock dreamtime_hit_piece_launch[1] = {
#include "data_inc/D_L07_00239A10.inc"
};
