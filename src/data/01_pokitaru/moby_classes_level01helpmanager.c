/* Repeated hint shown while the pause flag is temporarily clear. */
char pokitaru_periodic_hint[14] = {
#include "data_inc/D_L01_00223158.inc"
};

/* Shown once when the idle timer reaches its limit. */
char pokitaru_idle_hint[18] = {
#include "data_inc/D_L01_00223168.inc"
};

/* Shown on selected entries into the first help zone. */
char pokitaru_first_zone_hint[16] = {
#include "data_inc/D_L01_00223180.inc"
};

/* Shown after repeated door interactions. */
char pokitaru_door_hint[17] = {
#include "data_inc/D_L01_00223190.inc"
};

/* Shown on selected entries into the second help zone. */
char pokitaru_second_zone_hint[16] = {
#include "data_inc/D_L01_002231A8.inc"
};

/* Help shown on zone entry or when the zone timer expires. */
char pokitaru_timed_zone_help[19] = {
#include "data_inc/D_L01_002231B8.inc"
};

/* Help shown in the zone before the weapon has been seen. */
char pokitaru_weapon_zone_help[19] = {
#include "data_inc/D_L01_002231D0.inc"
};

/* Help gated by the zone visit counter. */
char pokitaru_help_9[19] = {
#include "data_inc/D_L01_002231E8.inc"
};

/* Help shown after repeated zone entries. */
char pokitaru_help_10[13] = {
#include "data_inc/D_L01_00223200.inc"
};

/* Message passed to the tutorial display routine for a zone containing the player. */
char pal_tutorial_zone_message[12] = {
#include "data_inc/D_PAL_L01_00224630.inc"
};
