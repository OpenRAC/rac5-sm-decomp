/* First activation creates the shared trail handle. */
s32 rail_spark_shared_handle[1] = {0}; /* D_L09_001F254C */

/* Activation patches the packed texture word for the spark. */
u32 rail_spark_texture[1] = {
#include "data_inc/D_L09_001F2550.inc"
};

/* Spark emission uses the count colors and random lifetime and size ranges. */
SparkBurst clank_spark_burst[1] = {
#include "data_inc/D_L09_0020C978.inc"
};
