/* USA LEVEL_01.REL:0x08CD10, 180 bytes.
 * Pinned GNU EE toolchain with -O1.
 * 168 linked bytes, 39 differing words from +0x04.
 * The first copy and the field writes use separate readings of the count. Reopen with the original base-register lifetimes and the two cycles before the divide.
 */
struct Position {
    float x, y, z;
};

struct Entry {
    struct Position position;
    int reserved;
    int tag;
    float angle, scaled, squared, inverse, half;
};

extern unsigned int D_001F62E0;
extern struct Entry D_0023F210[];

void func_08CD10(struct Position *position, int tag, float angle)
{
    unsigned int index = D_001F62E0;
    struct Entry *entry;
    float scaled, inverse, half;
    if (index >= 0x80)
        return;

    entry = &D_0023F210[index];
    scaled = angle * 5.0f;
    inverse = 2.0f / angle;
    entry->position = *position;
    half = angle * 0.5f;
    entry = &D_0023F210[D_001F62E0++];
    entry->tag = tag;
    entry->angle = angle;
    entry->scaled = scaled;
    entry->squared = scaled * scaled;
    entry->inverse = inverse;
    entry->half = half;
}
