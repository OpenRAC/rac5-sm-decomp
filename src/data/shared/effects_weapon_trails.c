/* Segment endpoints are written before trail emission. */
WeaponTrailStyle weapon_trail_style[1] = {
#include "data_inc/D_L03_00220118.inc"
};

/* Style passed with the trail segment for sparks. */
u32 weapon_trail_spark_style[18] = {
#include "data_inc/D_L03_00220150.inc"
};

/* Start and end points written for spark emission. */
WeaponSparkData weapon_spark_segment[1] = {
#include "data_inc/D_L03_00220198.inc"
};

/* Offset applied to both ends of the trail segment. */
KalidonOffset kalidon_weapon_trail_offset[1] = {
#include "data_inc/D_L03_0023B180.inc"
};

/* Offset applied to both ends of the spark segment. */
KalidonOffset kalidon_weapon_spark_offset[1] = {
#include "data_inc/D_L03_0023B190.inc"
};

/* Starts with the spark direction transformed by the weapon basis. */
u32 D_L03_0023B1A0[34] = {
#include "data_inc/D_L03_0023B1A0.inc"
};
