/* Initialized during level setup and used at the agent position. */
u32 agent_of_doom_effect[1] = {0}; /* D_L01_0020710C */

/* Pointer populated during level setup. */
u32 agent_of_doom_definition[5] = {
#include "data_inc/D_L01_00207110.inc"
};

/* Passed with the count during agent level setup. */
u32 agent_level_setup_input[4] = {
#include "data_inc/D_L01_0021B438.inc"
};
