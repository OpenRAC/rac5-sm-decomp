/* RAC5 role
 * Symbol: func_0A1248
 * Name: WriteOverlayPixel
 * Kind: descriptive
 * Subsystem: Graphics / Packed images
 * Confidence: medium
 * Behavior: Writes one pixel into one of four packed images. It does nothing
 *   when func_0A0230 returns 0 or when a coordinate is above 512. Mode 3
 *   stores a single bit in the image at D_002E1420 with 64 bytes per row, and
 *   the other modes store four bits in an image with 256 bytes per row.
 * Evidence: Modes 0 and 1 use two buffer pointers at 0x61810 and 0x6180C of
 *   D_0027FBF0, and mode 2 uses D_002C0BF0. The bit order is most significant
 *   first. The use of the images on screen is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0A1248; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0A1248 */
typedef struct {
    char pad_00[0x6180C];
    unsigned char *buf1_6180C;
    unsigned char *buf0_61810;
} Big;

extern Big D_0027FBF0;
extern unsigned char D_002C0BF0[];
extern unsigned char D_002E1420[];
extern long long func_0A0230(void);

static __inline__ unsigned char *SelectBuffer(int mode)
{
    switch (mode) {
    case 3:
        return D_002E1420;
    case 0:
        return D_0027FBF0.buf0_61810;
    case 1:
        return D_0027FBF0.buf1_6180C;
    case 2:
        return D_002C0BF0;
    default:
        return 0;
    }
}

void func_0A1248(unsigned short x, unsigned short y, int val, int mode)
{
    if (func_0A0230() == 0 || x > 0x200 || y > 0x200) {
        return;
    }
    if (mode == 3) {
        unsigned char *base;
        unsigned char *p;
        unsigned int bit;
        unsigned short column;
        unsigned short index;

        base = SelectBuffer(mode);
        bit = ~x & 7;
        column = x >> 3;
        index = y << 6;
        index += column;
        p = base + index;
        *p = (*p & ~(1 << bit)) | (val << bit);
    } else {
        unsigned char *p;
        unsigned int shift;
        unsigned char mask;

        p = SelectBuffer(mode);
        p += (y << 8) + (x >> 1);
        shift = (x & 1) ? 0 : 4;
        mask = 0xF << shift;
        val <<= shift;
        *p = (*p & ~mask) | val;
    }
}
