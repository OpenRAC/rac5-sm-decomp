/* Guards initial setup of the priority slots. */
u8 priority_slots_initialized[1] = {0}; /* D_L01_0020771C */

/* Incremented before packing the slot index into the handle. */
u16 priority_slot_generation[] = {
#include "data_inc/D_L01_0020771E.inc"
};
