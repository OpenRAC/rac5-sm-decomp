/* Number of ring owners submitted this frame. */
u8 race_ring_queue_count[1] = {0}; /* D_L22_001660D8 */

/* First byte counts ring owners inside the view planes. */
u8 race_ring_visible_count[15] = {
#include "data_inc/D_L22_001660D9.inc"
};
