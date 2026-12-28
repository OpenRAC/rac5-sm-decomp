/* Medic turret compares its timer with this delay. */
f32 medic_turret_time_threshold[1] = {
#include "data_inc/D_L06_001F774C.inc"
};

/* Spoken help line requested by the medic turret. */
char medic_turret_help_line[20] = {
#include "data_inc/D_L06_00211A38.inc"
};

/* Turret update submits the low byte of each entry. */
s32 medic_turret_event_ids[2] = {
#include "data_inc/D_L06_00211C50.inc"
};
