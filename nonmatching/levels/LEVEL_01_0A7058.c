/* USA LEVEL_01:0A7058, 504-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 524
 * bytes, 18 of 126 words. No matching credit.
 * Remaining issue: retail does not hoist the loop invariants of the
 * 512 by 512 bit loop (shifted row, bit mask, buffer address) and uses
 * eight saved registers; ee-gcc hoists them and needs a ninth. Same family
 * as the retained LEVEL_01_0A76A0 and LEVEL_01_0A6D18. -fno-gcse,
 * -fno-strength-reduce and -fno-expensive-optimizations do not change it.
 * Reopen with a fix for that family.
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
    unsigned char error;
    unsigned char reserved[3];
    unsigned char *run;
    int enabled;
} Rle;

extern unsigned char D_002F4D30[];
extern int func_0A7B30(unsigned short x, unsigned short y);
extern void func_135198(unsigned char *record, int source, int destination,
                        unsigned long long total, unsigned long long limit, int flags);
extern int func_1351D0(Rle *record, int count);
extern void *memset(void *dest, int byte, unsigned int length);

static __inline__ unsigned int read_nibble(unsigned short x,
                                           unsigned short y)
{
    unsigned int shift;
    if (x > 512 || y > 512 || D_002F4D30 == 0)
        return 0;
    shift = ((x ^ 1) & 1) * 4;
    return (D_002F4D30[y * 256 + (x >> 1)] & (unsigned char)(15 << shift)) >> shift;
}

int func_0A7058(int destination, int doubled)
{
    Rle stream;
    unsigned char *buf = (unsigned char *)0x70000000;
    unsigned int bit_index;
    unsigned int x, y;
    unsigned int bytes;

    memset(buf, 0, 4);
    buf[0] = doubled;
    bit_index = 1;
    for (y = 0; y < 512; y++) {
        for (x = 0; x < 512; x++) {
            if (read_nibble(x, y)) {
                unsigned int bit = func_0A7B30(x, y) != 0;
                unsigned int byte;
                if (doubled)
                    bit |= func_0A7B30(x + 1, y) != 0;
                byte = bit_index >> 3;
                if (byte < 0x4000) {
                    if (bit)
                        buf[byte] |= 1 << (bit_index & 7);
                    else
                        buf[byte] &= ~(1 << (bit_index & 7));
                }
                bit_index++;
                if (doubled)
                    x++;
            }
        }
    }
    bytes = (bit_index >> 3) + 1;
    if (bytes >= 0x4000)
        return -1;
    func_135198((unsigned char *)&stream, (int)buf, destination, bytes, 0x1000, 0);
    while (func_1351D0(&stream, 1) != 2) {
    }
    if (stream.error)
        return -1;
    return (int)stream.written;
}
