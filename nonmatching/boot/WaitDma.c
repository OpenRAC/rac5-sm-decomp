struct DmaChannel {
    volatile unsigned int control;
};

extern const char D_01F20CF8[];
extern int scePrintf(const char *format, ...);
extern void sceDmaPause(struct DmaChannel *channel);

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
