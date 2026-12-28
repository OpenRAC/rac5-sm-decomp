/* Sound played when the object breaks into sparks. */
u32 break_sparks_sound[11] = {
#include "data_inc/D_L02_0021C534.inc"
};

/* Upper limit for random delay and turn. */
f32 break_spark_random_limit[1] = {
#include "data_inc/D_L02_00234E60.inc"
};

/* First creation key for the broken replacement. */
u32 broken_object_key[1] = {
#include "data_inc/D_L02_00234E90.inc"
};

/* Second creation argument for the broken replacement. */
s32 broken_object_variant[32] = {
#include "data_inc/D_L02_00234EA0.inc"
};
