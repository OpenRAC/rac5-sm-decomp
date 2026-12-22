/* RAC5 role
 * Symbol: func_0ABF28
 * Name: UnpackMapBits
 * Kind: descriptive
 * Subsystem: Map / Saved exploration
 * Confidence: medium
 * Behavior: For a valid slot, unpacks the 4 KiB buffer of the slot and its
 *   variant into 0x8000 bytes and waits until the unpacker is done. Then it
 *   walks a grid of 512 by 512 cells; every cell whose nibble in D_0030F530 is
 *   not zero takes the next bit of the unpacked data and stores it as its own
 *   bit in D_0032FD60. When bit 0 of the data is set, each bit also covers the
 *   next cell. Returns 1, or 0 for an invalid slot or an unpack error.
 * Evidence: LEVEL_01:0x0A7058 is the matching packer: same grid, same nibble
 *   test, same first bit for pairs of cells. func_0ACB10 maps slot and variant
 *   to the index of the 4 KiB buffer after D_0020D12C. That the bits are the
 *   explored part of a map is read from the pair of functions and is not
 *   proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0ABF28; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0ABF28 */
typedef struct {
    char pad_00[0x38];
    unsigned char error;
    char pad_39[0x17];
} Request;

extern unsigned char *D_0020D12C;
extern unsigned char D_0030F530[];
extern unsigned char D_0032FD60[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_0ABBB0(unsigned int slot);
extern int func_0ACB10(unsigned int slot, int variant);
extern void func_1413E8(Request *request, unsigned char *source, unsigned char *target, unsigned long size);
extern int func_141420(Request *request, int wait);

/* Reads the 4-bit cell of a position that is still to be cut to 16 bits. */
static __inline__ int CellAt(int column, int row)
{
    unsigned int x = (unsigned short)column;
    unsigned int y = (unsigned short)row;
    unsigned char *cells;
    int nibble;
    int shift;
    int index;
    unsigned char mask;

    if (x <= 0x200 && y <= 0x200) {
        cells = D_0030F530;
        nibble = 0xF;
        if (cells != 0) {
            shift = ((x ^ 1) & 1) ? 4 : 0;
            x >>= 1;
            index = (y << 8) + x;
            cells += index;
            mask = nibble << shift;
            return (*cells & mask) >> shift;
        }
    }
    return 0;
}

static __inline__ void SetBit(unsigned short x, unsigned short y, int value)
{
    unsigned char *bits = D_0032FD60;
    unsigned char bit = 7 - (x & 7);
    unsigned short row = y << 6;
    unsigned short column = x >> 3;
    unsigned short index = column + row;
    int set = value << bit;

    bits[index] = (bits[index] & ~(1 << bit)) | set;
}

static __inline__ void Fill(void *p, int value, unsigned int size)
{
    memset(p, value, size);
}

static __inline__ int IsDone(Request *request)
{
    return func_141420(request, 1) == 2;
}

int func_0ABF28(int slot, int variant)
{
    struct {
        unsigned char bits[0x8000];
        Request request;
    } work;
    unsigned char **base;
    int offset;
    unsigned int index;
    unsigned int x;
    unsigned int y;
    int wide;

    if (!func_0ABBB0(slot))
        return 0;
    base = &D_0020D12C;
    offset = (func_0ACB10(slot, variant) << 12) + 0x1C80;
    Fill(work.bits, 0, sizeof(work.bits));
    func_1413E8(&work.request, *base + offset, work.bits, sizeof(work.bits));
    while (!IsDone(&work.request))
        ;
    if (work.request.error)
        return 0;
    wide = work.bits[0] & 1;
    index = 1;
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            if (CellAt(x, y)) {
                unsigned int byte = index >> 3;
                int mask = 1 << (index & 7);

                if (byte < 0x4000) {
                    int value = (work.bits[byte] & mask) != 0;

                    SetBit(x, y, value);
                    if (wide) {
                        SetBit(x + 1, y, value);
                        x++;
                    }
                }
                index++;
            }
        }
    }
    return 1;
}
