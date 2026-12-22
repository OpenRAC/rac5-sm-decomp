/* RAC5 role
 * Symbol: func_0A76A0
 * Name: RevealCellsAround
 * Kind: descriptive
 * Subsystem: Map / Bit grid
 * Confidence: high
 * Behavior: Marks the cells around a position of the 512 by 512 map in a
 *   packed one-bit grid. Nothing happens when func_0A69B8 returns 0 or the
 *   position is above 512. Every cell in the square from -8 to 8 around the
 *   position is marked when its nibble in D_002F4D30 is not empty, equals the
 *   nibble of the position itself and its squared distance is below 50. Near
 *   the borders the range is cut on one side.
 * Evidence: The nibble read and the bit index are those of LEVEL_01:0x0A7058
 *   and LEVEL_01:0x0A7B30, which read the same two tables. The upper limit is
 *   set to 0x1F8 near the far border although it is used as an offset; the
 *   reason is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A76A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0A76A0 */
extern unsigned char D_002F4D30[];
extern unsigned char D_00315560[];

extern long func_0A69B8(void);

static __inline__ int CellAt(unsigned short x, unsigned short y)
{
    unsigned char *cells;
    int nibble;
    int shift;
    int column;
    int row;
    int index;
    unsigned char mask;
    unsigned char value;

    if (x <= 0x200 && y <= 0x200) {
        cells = D_002F4D30;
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

/* Same read for a position that is still to be cut to 16 bits. */
static __inline__ int CellNear(int column, int row)
{
    unsigned int x = (unsigned short)column;
    unsigned int y = (unsigned short)row;
    unsigned char *cells;
    int nibble;
    int shift;
    int index;
    unsigned char mask;

    if (x <= 0x200 && y <= 0x200) {
        cells = D_002F4D30;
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

static __inline__ void SetBit(unsigned short x, unsigned short y)
{
    unsigned char *bits = D_00315560;
    unsigned short row = y << 6;
    unsigned short column = x >> 3;
    unsigned short index = column + row;

    bits[index] |= 0x80 >> (x & 7);
}

void func_0A76A0(unsigned short x, unsigned short y)
{
    short x0;
    short y0;
    short x1;
    short y1;
    short dx;
    short dy;
    int center;
    int cell;

    if (func_0A69B8() != 0 && x <= 0x200 && y <= 0x200) {
        x0 = -8;
        y0 = -8;
        x1 = 8;
        y1 = 8;
        center = CellAt(x, y);
        if (y < 8) {
            y0 = 0;
        } else if (y > 0x1F8) {
            y1 = 0x1F8;
        }
        if (x < 8) {
            x0 = 0;
        } else if (x > 0x1F8) {
            x1 = 0x1F8;
        }
        for (dy = y0; dy <= y1; dy++) {
            unsigned short squared = dy * dy;
            for (dx = x0; dx <= x1; dx++) {
                cell = CellNear(x + dx, y + dy);
                if (cell != 0 && center == cell && (unsigned short)(dx * dx) + squared < 50) {
                    SetBit(x + dx, y + dy);
                }
            }
        }
    }
}
