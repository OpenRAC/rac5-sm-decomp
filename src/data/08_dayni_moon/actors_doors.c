/* Sound selected for a door with the alternate flag. */
SoundPointer dayni_door_alternate_sound[1] = {0}; /* D_L08_00251A7C */

/* Leading sound pointer used when the alternate flag is clear. */
u32 dayni_door_default_sound[7] = {
#include "data_inc/D_L08_00251A80.inc"
};

/* Leading spring settings control the door step and velocity. */
DoorSpring dayni_door_spring[1] = {
#include "data_inc/D_L08_0026EDC8.inc"
};
