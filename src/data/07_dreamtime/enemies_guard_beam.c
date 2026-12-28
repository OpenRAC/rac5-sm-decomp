/* Setup writes the packet passed to each guard beam segment. */
GuardPacket guard_beam_packet[1] = {
#include "data_inc/D_L07_0021D000.inc"
};

/* Guard beam draws segments using the count returned by setup. */
s32 guard_beam_count[1] = {
#include "data_inc/D_L07_0021D050.inc"
};
