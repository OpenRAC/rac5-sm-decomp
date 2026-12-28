/* Referenced at the end of the first effect definition. */
u32 D_L01_00207C00[56] = {
#include "data_inc/D_L01_00207C00.inc"
};

/* Referenced at the end of the second effect definition. */
u32 D_L01_00207CE0[56] = {
#include "data_inc/D_L01_00207CE0.inc"
};

/* Referenced at the end of the third effect definition. */
u32 D_L01_00207DC0[56] = {
#include "data_inc/D_L01_00207DC0.inc"
};

/* Referenced at the end of the fourth effect definition. */
u32 D_L01_00207EA0[56] = {
#include "data_inc/D_L01_00207EA0.inc"
};

/* Auxiliary data referenced by the effect definition. */
u32 D_L01_002080F0[46] = {
#include "data_inc/D_L01_002080F0.inc"
};

/* First effect definition points here near its start. */
u32 D_L01_00208210[24] = {
#include "data_inc/D_L01_00208210.inc"
};

/* Second effect definition points here near its start. */
u32 D_L01_00208270[24] = {
#include "data_inc/D_L01_00208270.inc"
};

/* Third effect definition points here near its start. */
u32 D_L01_002082D0[24] = {
#include "data_inc/D_L01_002082D0.inc"
};

/* Fourth effect definition points here near its start. */
u32 D_L01_00208330[36] = {
#include "data_inc/D_L01_00208330.inc"
};

/* Effect definition stores a pointer to this block. */
u32 D_L01_002083C0[12] = {
#include "data_inc/D_L01_002083C0.inc"
};

/* Effect code reads parameters through the leading pointer. */
u32 D_L01_00208714[] = {
#include "data_inc/D_L01_00208714.inc"
};

/* Address stored in the effect parameter record. */
u32 D_L01_0021B5F8[14] = {
#include "data_inc/D_L01_0021B5F8.inc"
};

/* First colour registration receives this table immediately after the colour pointers. */
u32 D_L04_00220DB0[4] = {
#include "data_inc/D_L04_00220DB0.inc"
};

/* Second colour registration uses this table in its last field. */
u32 D_L04_00220DC0[20] = {
#include "data_inc/D_L04_00220DC0.inc"
};

/* Second colour registration points to this byte table. */
char D_L04_00220E10[5] = {
#include "data_inc/D_L04_00220E10.inc"
};

/* First word is initialised on demand and passed to the effect helper. */
s32 D_L04_00222660[12] = {
#include "data_inc/D_L04_00222660.inc"
};

/* First colour registration stores this table alongside its other pointers. */
u32 D_L04_00239828[10] = {
#include "data_inc/D_L04_00239828.inc"
};

/* Second colour registration stores this table in its first field. */
u32 D_L04_00239850[38] = {
#include "data_inc/D_L04_00239850.inc"
};

/* Effect helper receives this record and the caller sums two floats. */
PairedParticleSettings metalis_timed_effect_context[1] = {
#include "data_inc/D_L04_0023D8E0.inc"
};

/* The effect copies the opening vector into a local variable. */
u32 D_L04_00241BB0[34] = {
#include "data_inc/D_L04_00241BB0.inc"
};

/* The first vector is transformed into the anchor for scattered puffs. */
u32 D_L16_001D4BA8[] = {
#include "data_inc/D_L16_001D4BA8.inc"
};
