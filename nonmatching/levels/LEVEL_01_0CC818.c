/*
 * USA LEVEL_01.REL candidate [0x0CC818, 0x0CC974).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 324 / 348 bytes.
 * First differing word at +0x8.
 * Resolve the six-versus-seven-argument declarations against callers with
 * the coordinator before changing the call contract.
 */
struct Progress {
    unsigned char prefix[0x8C0];
    unsigned char bits[0x7D];
};

struct Milestone {
    unsigned int word0;
    unsigned int required;
    unsigned int word8;
    unsigned int condition_bit;
};

extern struct Progress *D_001F3FAC;
extern unsigned int D_001F3FBC;
extern int D_0032C018[];
extern const struct Milestone D_00214098[];

extern int func_02A3F0(unsigned int);
extern int func_0B98A0(int *, unsigned int, int, int, int, int);

void func_0CC818(void)
{
    unsigned int i;

    for (i = 0; i < 14; ++i) {
        const struct Milestone *milestone = &D_00214098[i];
        const unsigned char *bits = D_001F3FAC->bits;
        unsigned int total = 0;
        unsigned int byte;
        int colour;

        for (byte = 0x77; byte < 0x7d; ++byte) {
            unsigned char mask = 1;
            unsigned char value = bits[byte];
            do {
                if (value & mask)
                    ++total;
                mask <<= 1;
            } while (mask);
        }
        D_001F3FBC = total;
        colour = (int)0xff808080U;
        if (total >= milestone->required && func_02A3F0(milestone->condition_bit))
            colour = -1;
        func_0B98A0(D_0032C018, i, 0, colour, colour, (int)0xff808080U);
        func_0B98A0(D_0032C018, i, 1, colour, colour, (int)0xff808080U);
    }
}
