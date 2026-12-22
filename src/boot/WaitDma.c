/* RAC5 role
 * Symbol: WaitDma
 * Name: WaitDmaChannel
 * Kind: descriptive
 * Subsystem: Hardware / DMA
 * Confidence: high
 * Behavior: Waits until a DMA channel is idle. After 0x1000000 polls it prints
 *   a message and pauses the channel, and keeps doing so on every further poll
 *   until the channel stops.
 * Evidence: sceDmaSend calls this body before it programs a channel. The polled
 *   bit 0x100 is the start bit of a DMA channel control register. The name
 *   WaitDma comes from earlier work.
 * Scope: SCUS_976.15, BOOT 0x01E9CD10, one placement
 */

/* USA boot 0x01E9CD10, 112 bytes. The control word is a hardware register,
 * hence volatile.
 */
struct DmaChannel {
    volatile unsigned int control;
};

extern const char D_01F20CF8[];
extern void scePrintf(const char *format, ...);
extern int sceDmaPause(struct DmaChannel *channel);

void WaitDma(struct DmaChannel *channel)
{
    int remaining = 0x1000000;

    if (channel->control & 0x100) {
        do {
            --remaining;
            if (remaining < 0) {
                scePrintf(D_01F20CF8);
                sceDmaPause(channel);
            }
        } while (channel->control & 0x100);
    }
}
