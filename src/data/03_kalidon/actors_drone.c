/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_drone_piece_ids[4] = {
#include "data_inc/D_L03_00238F58.inc"
};

/* Piece index selects the matrix key used to place the spawned object. */
s32 kalidon_drone_matrix_keys[4] = {
#include "data_inc/D_L03_00238F68.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion kalidon_drone_piece_motion[1] = {
#include "data_inc/D_L03_00238F78.inc"
};

/* Ranges for the launch vector scale and the size and duration of the piece. */
PieceLaunch kalidon_drone_piece_launch[1] = {
#include "data_inc/D_L03_00238F90.inc"
};
