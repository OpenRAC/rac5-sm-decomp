/* USA LEVEL_01.REL:0x0A6D18, 576 bytes. Decodes a compressed one-bit grid through a four-bit mask.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 568 linked bytes,
 * 126 differing words by position, first differing byte +0x2C.
 * Reopen when the next source hypothesis can be tested. Recover the mask helper's pointer and 16-bit coordinate lifetimes, then compare the large stack-frame setup and the memset site.
 */

typedef struct Rle {
    int state;
    unsigned char *src;
    unsigned char *dst;
    int pad_0C;
    long long total;
    long long pad_18;
    long long written;
    long long limit;
    long long done;
    char error;
    unsigned char reserved[3];
    unsigned char *run;
    int enabled;
} Rle;

extern unsigned char *D_001F3FAC;
extern unsigned char D_002F4D30[];
extern unsigned char D_00315560[];
extern int func_0A69A0(unsigned int slot);
extern int func_0A7900(unsigned int slot, int arg);
extern void func_134F68(unsigned char *record, int source, int destination,
                        unsigned long long limit);
extern int func_134FA0(Rle *record, int count);
extern void *memset(void *dest, int byte, unsigned int length);

static inline unsigned int read_nibble(const unsigned char *mask, unsigned short x,
                                       unsigned short y)
{
    unsigned int shift;
    if (x > 512 || y > 512 || !mask)
        return 0;
    shift = (x & 1) ? 0 : 4;
    return (mask[y * 256 + (x >> 1)] & (unsigned char)(15 << shift)) >> shift;
}

static inline void write_bit(unsigned short x, unsigned short y, unsigned int bit)
{
    unsigned short byte = (x >> 3) + y * 64;
    unsigned char shift = 7 - (x & 7);
    D_00315560[byte] = (D_00315560[byte] & ~(1 << shift)) | (bit << shift);
}

int func_0A6D18(unsigned int slot, int arg)
{
    unsigned char pixels[0x8000];
    Rle stream;
    unsigned int x, y, source_bit;
    int index;
    unsigned int double_pixels;

    if (!func_0A69A0(slot))
        return 0;
    index = func_0A7900(slot, arg);
    memset(pixels, 0, sizeof(pixels));
    func_134F68((unsigned char *)&stream, (int)(D_001F3FAC + (index << 12) + 0x1c80),
                (int)pixels, sizeof(pixels));
    while (func_134FA0(&stream, 1) != 2) {
    }
    if (stream.error)
        return 0;
    double_pixels = pixels[0] & 1;
    source_bit = 1;
    for (y = 0; y < 512; y++) {
        for (x = 0; x < 512; x++) {
            if (read_nibble(D_002F4D30, x, y)) {
                unsigned int byte = source_bit >> 3;
                if (byte < 0x4000) {
                    unsigned int bit = (pixels[byte] & (1 << (source_bit & 7))) != 0;
                    write_bit(x, y, bit);
                    if (double_pixels)
                        write_bit(++x, y, bit);
                }
                source_bit++;
            }
        }
    }
    return 1;
}
