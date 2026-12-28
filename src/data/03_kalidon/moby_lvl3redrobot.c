/* Five directions normalized at setup and transformed during the update. */
RedRobotDirections red_robot_directions[1] = {
#include "data_inc/D_L03_00221458.inc"
};

/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_red_robot_piece_ids[5] = {
#include "data_inc/D_L03_0023E128.inc"
};

/* Ranges for the launch vector scale and the size and duration of the piece. */
PieceLaunch kalidon_red_robot_piece_launch[1] = {
#include "data_inc/D_L03_0023E158.inc"
};
