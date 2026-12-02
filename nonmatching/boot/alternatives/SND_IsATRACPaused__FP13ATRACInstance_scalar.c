/* USA boot SND_IsATRACPaused__FP13ATRACInstance at 0x01E92528.
 * Based on Linkinito's retained reconstruction. The return is 0 or 1.
 * An instance reports paused only when it is playing and its byte at +0x78
 * is nonzero. The stopped case skips the byte read.
 * Pinned GNU -O2 -G0 and SN link produce 68 of 72 body bytes, with nine
 * differing words from +0x1C. Revisit with a measured boolean return path
 * that keeps the comparison result separate through the common return.
 */
typedef struct ATRACInstance {
    unsigned char unknown[0x78];
    unsigned char paused;
    unsigned char tail[3];
} ATRACInstance;

extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *instance);

int SND_IsATRACPaused__FP13ATRACInstance(ATRACInstance *instance)
{
    unsigned char paused;

    paused = 0;
    if (SND_IsATRACPlaying__FP13ATRACInstance(instance)) {
        paused = instance->paused != 0;
    }
    return paused;
}
