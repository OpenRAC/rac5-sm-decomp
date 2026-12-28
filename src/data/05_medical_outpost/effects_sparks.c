/* Image index inserted before creating the spark effect. */
u32 outpost_spark_flags[1] = {
#include "data_inc/D_L05_001F7804.inc"
};

/* Passed with the tail and spark direction. */
u32 outpost_spark_tail_handle[1] = {
#include "data_inc/D_L05_001F780C.inc"
};

/* Ten pairs of distances along the right and forward axes. */
SparkOffset outpost_spark_offsets[10] = {
#include "data_inc/D_L05_00211318.inc"
};
