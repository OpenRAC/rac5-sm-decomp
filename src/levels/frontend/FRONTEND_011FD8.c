/* FRONTEND:0x011FD8, 296 bytes. Blends two packed colour words channel by channel through a float helper, then reassembles the result. */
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
    from = blend->from;
    to = blend->to;
    output = func_0240A0(t * (float)(int)(((to >> 24) - (from >> 24))) + (float)(int)(from >> 24)) << 24;
    channel = (from >> 16) & 0xFF;
    output |= func_0240A0(t * (float)(int)(((to >> 16) & 0xFF) - channel) + (float)channel) << 16;
    channel = (from >> 8) & 0xFF;
    output |= func_0240A0(t * (float)(int)(((to >> 8) & 0xFF) - channel) + (float)channel) << 8;
    output |= func_0240A0(t * (float)(int)((to & 0xFF) - (from & 0xFF)) + (float)(int)(from & 0xFF));
    return output;
}
