/* Submitted with the halo quad. */
u32 blaster_card_halo_descriptor[1] = {
#include "data_inc/D_L01_00207218.inc"
};

/* Submitted with the inner quad. */
u32 blaster_card_inner_descriptor[1] = {
#include "data_inc/D_L01_0020721C.inc"
};

/* Submitted with the white quad. */
u32 blaster_card_white_descriptor[1] = {
#include "data_inc/D_L01_00207220.inc"
};

/* Shared by the spark and smoke emission calls. */
s32 blaster_hit_emitter[1] = {
#include "data_inc/D_L01_00207230.inc"
};

/* Used to allocate the optional glow particle. */
s32 blaster_glow_emitter[1] = {
#include "data_inc/D_L01_00207234.inc"
};

/* The shot preset supplies the maximum spark size and color. */
ShotSparkStyle blaster_spark_style[1] = {
#include "data_inc/D_L01_00207268.inc"
};

/* The shot preset supplies the maximum smoke size and color. */
u32 blaster_smoke_style[] = {
#include "data_inc/D_L01_00207290.inc"
};

/* Shot rows supply halo color inner color and card size. */
u32 D_L01_0021CD10[174] = {
#include "data_inc/D_L01_0021CD10.inc"
};
