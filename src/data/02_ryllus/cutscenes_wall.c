/* Handle passed with the wall cutscene cone. */
u32 wall_cutscene_cone_handle[1] = {
#include "data_inc/D_L02_0021D61C.inc"
};

/* Sound played by the wall cutscene. */
u32 wall_cutscene_sound[3] = {
#include "data_inc/D_L02_0021D620.inc"
};

/* Reference direction for the wall cutscene dot product. */
WallDirection wall_cutscene_direction[1] = {
#include "data_inc/D_L02_0023B4D0.inc"
};

/* Position used to compute the step from the object. */
LocalPointSlot wall_cutscene_destination[1] = {
#include "data_inc/D_L02_0023B4E8.inc"
};

/* First vector supplies the cone position. */
u32 wall_cone_position[34] = {
#include "data_inc/D_L02_0023B4F8.inc"
};
