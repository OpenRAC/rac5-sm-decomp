/*
 * USA LEVEL_01.REL candidate [0x0B1620, 0x0B17BC).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 356 / 412 bytes.
 * First differing word at +0x0.
 * Recover the clamp idiom through its callers and compare its stack values
 * and division layout under an accepted route.
 */
struct Bounds {
    float xmin;
    float ymin;
    float xmax;
    float ymax;
};

extern struct Bounds *D_001FC188;
extern unsigned char D_001FC17C;
extern int func_02A3F0(unsigned int);
extern void func_0AD4D8(int, short, short, unsigned short, unsigned short,
                        unsigned int);

static inline short clamp_percent(short value)
{
    return value < 0 ? 0 : value > 100 ? 100 : value;
}

void func_0B1620(unsigned int colour, float x, float y)
{
    short x_percent;
    short y_percent;
    float x_distance;
    float x_span, y_span;

    if (!D_001FC188)
        return;
    if (func_02A3F0(4))
        x_distance = D_001FC188->xmax - x;
    else
        x_distance = x - D_001FC188->xmin;
    x_span = D_001FC188->xmax - D_001FC188->xmin;
    x_percent = clamp_percent((short)(int)((x_distance * 100.0f) / x_span));

    y_span = D_001FC188->ymax - D_001FC188->ymin;
    y_percent = clamp_percent((short)(int)(((y - D_001FC188->ymin) * 100.0f) / y_span));
    colour = (colour & 0x00ffffffU) | ((unsigned int)D_001FC17C << 24);
    func_0AD4D8(0x53, x_percent + 4, y_percent + 10, 4, 4, colour);
}
