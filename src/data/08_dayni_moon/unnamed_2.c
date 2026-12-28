u8 D_L08_002787A7[1] = {0}; /* D_L08_002787A7 */

u32 D_L08_002787A8[1] = {
#include "data_inc/D_L08_002787A8.inc"
};

u32 D_L08_002787AC[55] = {
#include "data_inc/D_L08_002787AC.inc"
};

/* Passed as the second argument when setting up a pool. */
u8 D_L08_00278888[160] = {
#include "data_inc/D_L08_00278888.inc"
};

u8 D_L08_0027938D[123] = {
#include "data_inc/D_L08_0027938D.inc"
};

/* Five time thresholds and scale factors for computing an amount. */
TimeScale dayni_amount_curve[5] = {
#include "data_inc/D_L08_00279E70.inc"
};

/* Three time thresholds and scale factors for computing an amount. */
ShortTimeCurve dayni_short_amount_curve[1] = {
#include "data_inc/D_L08_00279E98.inc"
};

/* Motion callback passes this value with the current transform. */
s32 D_L08_00279F28[1] = {
#include "data_inc/D_L08_00279F28.inc"
};

/* Scaled before assignment to a shared record. */
f32 D_L08_00279F2C[1] = {
#include "data_inc/D_L08_00279F2C.inc"
};

/* Animation selection uses this table with the current state. */
u32 D_L08_00279F30[3] = {
#include "data_inc/D_L08_00279F30.inc"
};

/* First float passed to the animation call when changing state. */
u32 D_L08_00279F3C[3] = {
#include "data_inc/D_L08_00279F3C.inc"
};

/* Emitter setup receives a preset containing a vector. */
EmitterVector D_L08_00279F88[1] = {
#include "data_inc/D_L08_00279F88.inc"
};

u32 D_L08_00279FAC[1] = {0}; /* D_L08_00279FAC */

u32 D_L08_0027AA50[44] = {
#include "data_inc/D_L08_0027AA50.inc"
};

char D_PAL_L08_00239280[8] = {
#include "data_inc/D_PAL_L08_00239280.inc"
};

u32 D_PAL_L08_0027BF50[44] = {
#include "data_inc/D_PAL_L08_0027BF50.inc"
};
