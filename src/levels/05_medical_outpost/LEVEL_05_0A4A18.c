/* RAC5 role
 * Symbol: func_0A4A18
 * Name: RepaintTileMapForMode
 * Kind: descriptive
 * Subsystem: Map / Tile grid
 * Confidence: medium
 * Behavior: Visits all 512 by 512 cells of the packed 4-bit map held in
 *   D_0029FBF0 and writes replacement values through func_0A5F90: cells whose
 *   bit is set in the companion bit grid are copied with value 5 turned into
 *   14, value 5 elsewhere is kept or becomes 13 depending on two progress
 *   checks, and in mode 4 the values 4 and 9 become 2 and 3. Returns 0 without
 *   any work when func_0A4F78 refuses, otherwise 1.
 * Evidence: func_0A60F0 tests one bit of a packed grid and func_0A5F90
 *   writes one packed cell at the same coordinates. What the individual cell
 *   values and the two progress checks (func_023E60, func_026148) stand for is
 *   still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0A4A18; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0A4A18 */
typedef struct {
    char pad_00[0x6180C];
    unsigned char *buf1_6180C;
    unsigned char *buf0_61810;
} Big;

extern Big D_0029FBF0;
extern int D_001E5C60;

extern long long func_0A4F78(void);
extern int func_023E60(int id, int arg);
extern int func_026148(int id, unsigned char mask);
extern int func_0A60F0(unsigned short x, unsigned short y);
extern void func_0A5F90(unsigned short x, unsigned short y, int val, int mode);

static __inline__ int GetTile(unsigned short x, unsigned short y)
{
    int nibble;
    int shift;

    if (x < 0x201 && y < 0x201) {
        unsigned char *p = D_0029FBF0.buf0_61810;

        nibble = 0xF;
        if (p != 0) {
            unsigned char mask;

            shift = ((x ^ 1) & 1) ? 4 : 0;
            mask = nibble << shift;
            return (p[y * 0x100 + (x >> 1)] & mask) >> shift;
        }
    }
    return 0;
}

int func_0A4A18(void)
{
    unsigned short x;
    unsigned short y;
    int tile;
    int ice;
    int flag;
    int done;
    unsigned char hit;

    if (func_0A4F78() == 0) {
        return 0;
    }
    ice = func_023E60(0x17, -1);
    flag = 0;
    if (func_026148(0x9C, 0xFF) != 0 || ice != 0) {
        flag = 1;
    }
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            hit = func_0A60F0(x, y);
            tile = GetTile(x, y);
            if (D_001E5C60 == 4) {
                done = 0;
                if (flag) {
                    switch (tile) {
                    case 4:
                        tile = 2;
                        done = 1;
                        break;
                    case 9:
                        done = 1;
                        tile = 3;
                        break;
                    }
                }
                if (done) {
                    func_0A5F90(x, y, tile, 1);
                    continue;
                }
            }
            if (hit != 0) {
                if (tile == 5) {
                    tile = 0xE;
                }
                func_0A5F90(x, y, tile, 1);
            } else if (ice != 0) {
                if (tile == 5) {
                    func_0A5F90(x, y, 5, 1);
                }
            } else if (D_001E5C60 == 4 && flag && tile == 5) {
                func_0A5F90(x, y, 0xD, 1);
            }
        }
    }
    return 1;
}
