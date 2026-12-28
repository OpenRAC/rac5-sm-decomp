/* The first word caches the sound played by the drone. */
u32 D_L03_0022173C[4] = {
#include "data_inc/D_L03_0022173C.inc"
};

/* Passed with the drone turn rates and direction. */
f32 mungo_drone_turn_settings[4] = {
#include "data_inc/D_L03_0023FC88.inc"
};

/* Three coefficients used to smooth drone speed. */
f32 mungo_drone_speed_spring[3] = {
#include "data_inc/D_L03_0023FC98.inc"
};

/* Piece index selects the identifier passed to the object spawner. */
s32 mungo_drone_piece_ids[4] = {
#include "data_inc/D_L03_0023FCA8.inc"
};

/* Piece index selects the matrix key used to place the spawned object. */
s32 mungo_drone_matrix_keys[4] = {
#include "data_inc/D_L03_0023FCB8.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion mungo_drone_piece_motion[1] = {
#include "data_inc/D_L03_0023FCC8.inc"
};

/* Opening ranges set launch vector scale and piece size and duration. */
u32 D_L03_0023FCE0[38] = {
#include "data_inc/D_L03_0023FCE0.inc"
};
