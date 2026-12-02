/*
 * USA LEVEL_01.REL 0x0A76A0, 596-byte nonmatching body.
 * pinned / gnu-ee-trial (-O2 -G0) links 528 bytes, with 148 differing words
 * and first differing byte +0x0.
 * Recover the original inlined sampler and induction-variable lifetimes
 * using the nibble writer and grid reader.
 */
extern long long func_0A69B8(void);
extern unsigned char D_002F4D30[];
extern unsigned char D_00315560[];

void func_0A76A0(unsigned short x, unsigned short y)
{
    short min_x = -8;
    short min_y = -8;
    short max_x = 8;
    short max_y = 8;
    short dy;
    short dx;
    int color;
    unsigned int shift;

    if (func_0A69B8() == 0 || x > 0x200 || y > 0x200)
        return;

    shift = ((x ^ 1) & 1) * 4;
    color = (D_002F4D30[y * 0x100 + (x >> 1)] & (unsigned char)(0xF << shift)) >> shift;
    if (y < 8)
        min_y = 0;
    else if (y > 0x1F8)
        max_y = 0x1F8;
    if (x < 8)
        min_x = 0;
    else if (x > 0x1F8)
        max_x = 0x1F8;

    for (dy = min_y; dy <= max_y; ++dy) {
        unsigned short row = y + dy;
        for (dx = min_x; dx <= max_x; ++dx) {
            unsigned short column = x + dx;
            int sample = 0;
            if (column <= 0x200 && row <= 0x200) {
                shift = ((column ^ 1) & 1) * 4;
                sample = (D_002F4D30[row * 0x100 + (column >> 1)] &
                          (unsigned char)(0xF << shift)) >> shift;
            }
            if (sample != 0 && sample == color &&
                (unsigned short)(dx * dx) + (unsigned short)(dy * dy) < 0x32) {
                unsigned short offset = row * 0x40 + (column >> 3);
                D_00315560[offset] |= 0x80 >> (column & 7);
            }
        }
    }
}
