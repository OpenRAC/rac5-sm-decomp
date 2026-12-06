/* USA boot. With the pinned GNU route, linked 112 of 112 bytes.
   First difference +0x0, 12 differing words.
   Recover the timeout counter's live range across the status reload and calls. */
/* Wait for a DMA channel to stop, invoking the retail timeout handling. */
typedef struct DmaChannel {
    volatile unsigned int control;
} DmaChannel;

extern const char D_01F20CF8[];
extern int scePrintf(const char *format, ...);
extern void sceDmaPause(DmaChannel *channel);

void WaitDma(DmaChannel *channel) {
    int remaining = 0x1000000;
    while (channel->control & 0x100) {
        if (--remaining < 0) {
            scePrintf(D_01F20CF8);
            sceDmaPause(channel);
        }
    }
}
