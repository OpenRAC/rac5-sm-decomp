/* USA LEVEL_01:0x079820. Update the queued colour of an object. */
typedef struct {
    char pad00[0x64];
    unsigned int colour_flags;
    unsigned int colour;
} ColourObject;

typedef struct {
    ColourObject *object;
    unsigned char combined;
} ColourEntry;

extern int *func_07A538(int wanted);
extern unsigned int D_001F6114;
extern ColourEntry D_0023A430[];

static inline unsigned int add_channel(unsigned int a, unsigned int b)
{
    unsigned int value = a + b;
    return value < 255 ? value : 255;
}

void func_079820(ColourObject *object, unsigned int colour, int combine, int high_bit)
{
    ColourEntry *entry = (ColourEntry *)func_07A538((int)object);
    unsigned int bit6 = ((high_bit ^ 1) & 1) << 6;
    unsigned int bit7 = (high_bit & 1) << 7;

    if (entry) {
        if (entry->combined || (!combine && !high_bit)) {
            entry->combined = 1;
        } else {
            unsigned int previous = object->colour;
            unsigned int r = add_channel(previous & 255, colour & 255);
            unsigned int g = add_channel((previous >> 8) & 255, (colour >> 8) & 255);
            unsigned int b = add_channel((previous >> 16) & 255, (colour >> 16) & 255);
            unsigned int a = add_channel(previous >> 24, colour >> 24);
            colour = r | (g << 8) | (b << 16) | (a << 24);
        }
        object->colour = colour;
        object->colour_flags = ((object->colour_flags & ~0x40U) | bit6) & ~0x80U;
        object->colour_flags |= bit7;
    } else {
        object->colour = colour;
        object->colour_flags = ((object->colour_flags & ~0x40U) | bit6) & ~0x80U;
        object->colour_flags |= bit7;
        entry = &D_0023A430[D_001F6114++];
        entry->combined = (combine != 0) | (high_bit != 0);
        entry->object = object;
    }
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 420 of 544 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Try a clamp derived from the original operand-selection lifetime and account for both flag-bit writes.
 */
