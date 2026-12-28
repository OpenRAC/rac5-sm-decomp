/* Enables menu mode processing */
u8 menu_mode_active[1] = {0}; /* D_L01_001FCA05 */

/* Float read during pause and restored by the menu update */
f32 D_L01_001FCA10[1] = {
#include "data_inc/D_L01_001FCA10.inc"
};

/* Decremented when the current mode passes the filter */
s32 pause_mode_countdown[1] = {0}; /* D_L01_001FCA14 */

/* Mode allowed to advance the pause countdown */
s32 pause_mode_filter[1] = {0}; /* D_L01_001FCA18 */
