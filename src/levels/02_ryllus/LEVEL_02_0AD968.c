/* RAC5 role
 * Symbol: func_0AD968
 * Name: SavePackedGridBits
 * Kind: descriptive
 * Subsystem: Map / Bit grid storage
 * Confidence: medium
 * Behavior: Walks a grid of 512 by 512 cells and, for every cell whose
 *   nibble in D_0030C230 is not zero, appends one bit that tells whether
 *   func_0AE440 reports the cell. With the pairs argument set, each bit covers
 *   two neighbouring cells and the argument is kept in the first byte. The
 *   bits are built at 0x70000000 and handed to a request together with the
 *   target and the byte count. The function waits for the request and returns
 *   its result, or -1 on an error or when the data would not fit in 0x4000
 *   bytes.
 * Evidence: func_0AE440 is the accepted test of one bit in a packed grid,
 *   func_13B548 fills the request with source, target and size, and
 *   func_13B580 is polled until it returns 2. That the grid is the map of the
 *   level is not shown in this body.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0AD968; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0AD968 */
typedef struct {
    char pad_00[0x20];
    long long result;
    char pad_28[0x10];
    unsigned char error;
    char pad_39[0xF];
} Request;

extern unsigned char D_0030C230[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_0AE440(unsigned short x, unsigned short y);
extern void func_13B548(Request *request, unsigned char *source, void *target, unsigned int size,
                        unsigned long long mode, int flag);
extern int func_13B580(Request *request, int wait);

static __inline__ int CellAt(unsigned short x, unsigned short y)
{
    int nibble;
    int shift;
    int column;
    int row;
    int index;
    unsigned char *cells;
    unsigned char mask;
    unsigned char value;

    if (x <= 0x200 && y <= 0x200) {
        cells = D_0030C230;
        nibble = 0xF;
        if (cells != 0) {
            column = x >> 1;
            shift = (x ^ 1) & 1;
            row = y << 8;
            index = row + column;
            shift <<= 2;
            cells = &cells[index];
            mask = nibble << shift;
            value = *cells;
            return (value & mask) >> shift;
        }
    }
    return 0;
}

static __inline__ void PutBit(unsigned char *bits, unsigned int index, int value)
{
    unsigned int byte = index >> 3;
    int mask;

    mask = index & 7;
    mask = 1 << mask;
    if (byte < 0x4000) {
        if (value) {
            bits[byte] |= mask;
        } else {
            bits[byte] &= ~mask;
        }
    }
}

static __inline__ int IsDone(Request *request)
{
    return func_13B580(request, 1) == 2;
}

int func_0AD968(void *target, int pairs)
{
    Request request;
    unsigned char *bits;
    unsigned int index;
    unsigned int size;
    unsigned int x;
    unsigned int y;
    int set;

    bits = (unsigned char *)0x70000000;
    memset(bits, 0, 4);
    index = 1;
    bits[0] = pairs;
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            if (CellAt(x, y) != 0) {
                set = func_0AE440(x, y) != 0;
                if (pairs) {
                    set |= func_0AE440(x + 1, y) != 0;
                }
                PutBit(bits, index, set);
                index++;
                if (pairs) {
                    x++;
                }
            }
        }
    }
    size = (index >> 3) + 1;
    if (size < 0x4000) {
        func_13B548(&request, (unsigned char *)0x70000000, target, size, 0x1000, 0);
        while (!IsDone(&request)) {
        }
        if (request.error == 0) {
            return (int)request.result;
        }
    }
    return -1;
}
