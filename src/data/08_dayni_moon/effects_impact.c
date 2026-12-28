/* Landing starts a splash with this handle. */
ResourceSlot falling_object_splash_emitter[1] = {
#include "data_inc/D_L08_00251DCC.inc"
};

/* Landing starts a ring with this handle. */
ResourceSlot falling_object_ring_emitter[1] = {
#include "data_inc/D_L08_00251DD0.inc"
};

/* Landing uses the sound referenced at the start. */
u32 falling_object_sound[10] = {
#include "data_inc/D_L08_00251DD4.inc"
};

/* Effect handle used when an object breaks at the hit point. */
ResourceSlot dayni_break_emitter[1] = {
#include "data_inc/D_L08_0025205C.inc"
};

/* Falling object damage selected by difficulty. */
f32 dayni_falling_damage[2] = {
#include "data_inc/D_L08_00270340.inc"
};

/* First profile assigned to the landing ring. */
u32 landing_ring_profile_a[16] = {
#include "data_inc/D_L08_00270348.inc"
};

/* Second profile assigned to the landing ring. */
u32 landing_ring_profile_b[44] = {
#include "data_inc/D_L08_00270388.inc"
};
