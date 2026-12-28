/* Quick selection tests this flag alongside layout and page state. */
u8 D_L01_001F3FC0[1] = {0}; /* D_L01_001F3FC0 */

/* Indexed by player to gate quick select drawing. */
u8 quick_select_visible[1] = {0}; /* D_L01_002015F0 */

/* Tested on an alternate quick select input path. */
u8 D_L01_002015F2[1] = {
#include "data_inc/D_L01_002015F2.inc"
};

/* Per player flag set and consumed by quick select input. */
u8 D_L01_002015F8[12] = {
#include "data_inc/D_L01_002015F8.inc"
};
