/* Shared source for the decoy slots. */
BeamSlotSource decoy_slot_source[1] = {
#include "data_inc/D_L01_00208A20.inc"
};

/* Both rings use this template and divide their fade by its third float. */
DecoyRingSettings decoy_ring_template[1] = {
#include "data_inc/D_L01_00208A68.inc"
};

/* Leading counter incremented when a decoy is created. */
u32 decoy_spawn_count[] = {
#include "data_inc/D_L01_00208A94.inc"
};
