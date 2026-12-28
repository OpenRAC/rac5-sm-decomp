/* Passed to the proxy setup during turret activation. */
u32 medic_turret_proxy_settings[8] = {
#include "data_inc/D_L06_00211C20.inc"
};

/* Pitch components use the same spring while aiming. */
TurnSpring medic_turret_pitch_spring[1] = {
#include "data_inc/D_L06_00211C40.inc"
};
