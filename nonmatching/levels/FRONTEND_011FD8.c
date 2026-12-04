/* USA FRONTEND.REL:0x011FD8. Retained C candidate.
 * GCC pinned, GNU EE assembler, -O2 -G0.
 * 296 bytes, 11 differing words from +0x0C at the representative.
 * Reopen with the original channel load and temporary lifetimes.
 */
typedef struct {
    unsigned int from;
    unsigned int to;
    float t;
} Blend;

extern unsigned int func_0240A0(float value);

unsigned int func_011FD8(const Blend *blend)
{
    float t;
    unsigned int from;
    unsigned int to;
    unsigned int output;
    int channel;

    t = blend->t;
    to = blend->to;
    from = blend->from;
    channel = to >> 24;
    output = func_0240A0(t * (float)(channel - (int)(from >> 24))
                       + (float)(int)(from >> 24)) << 24;
    channel = (from >> 16) & 0xFF;
    output |= func_0240A0(t * (float)(int)(((to >> 16) & 0xFF) - channel)
                        + (float)channel) << 16;
    channel = (from >> 8) & 0xFF;
    output |= func_0240A0(t * (float)(int)(((to >> 8) & 0xFF) - channel)
                        + (float)channel) << 8;
    output |= func_0240A0(t * (float)(int)((to & 0xFF) - (from & 0xFF))
                        + (float)(int)(from & 0xFF));
    return output;
}
