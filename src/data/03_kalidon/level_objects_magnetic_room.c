/* Beam settings used between the player and the object. */
MagneticBeamConfig magnetic_room_beam_config[1] = {
#include "data_inc/D_L03_00221328.inc"
};

/* Handle used when emitting the burst. */
u32 magnetic_room_burst_handle[1] = {
#include "data_inc/D_L03_0022136C.inc"
};

/* Packed texture argument for the sprite at the burst position. */
u32 magnetic_room_sprite_texture[1] = {
#include "data_inc/D_L03_00221370.inc"
};

/* Starts with elapsed time in seconds, reset by the room update. */
u32 magnetic_room_elapsed[6] = {
#include "data_inc/D_L03_00221374.inc"
};

/* Message sent to the magnetic room display slot. */
char magnetic_room_message[21] = {
#include "data_inc/D_L03_0023D500.inc"
};

/* Magnetic room burst points to these settings. */
u32 D_L03_0023D5A0[42] = {
#include "data_inc/D_L03_0023D5A0.inc"
};
