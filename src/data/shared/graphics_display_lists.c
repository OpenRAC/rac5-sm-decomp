/* Fixed command packet copied before the quad coordinates */
QuadModePacket textured_quad_packet[1] = {
#include "data_inc/D_L01_001F6880.inc"
};

/* First byte selects antialiasing when the first vertex is opaque. */
u8 try_antialias[] = {
#include "data_inc/D_L01_001F68A8.inc"
};
