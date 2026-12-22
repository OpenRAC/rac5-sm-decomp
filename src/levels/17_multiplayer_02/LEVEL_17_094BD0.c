/* RAC5 role
 * Symbol: func_094BD0
 * Name: RepaintTileMapForMode
 * Kind: descriptive
 * Subsystem: Map / Tile grid
 * Confidence: medium
 * Behavior: Visits all 512 by 512 cells of the tile map and writes
 *   replacement values through func_095620. Cells whose bit is set in the
 *   companion grid are written back with value 5 turned into 14, value 5
 *   elsewhere is kept or becomes 13 depending on two progress checks, and in
 *   mode 4 the values 4 and 9 become 2 and 3. Returns 0 without any work when
 *   func_094E28 refuses, otherwise 1. In this module the map buffer is absent,
 *   so every cell reads as 0.
 * Evidence: It is the multiplayer copy of LEVEL_01 0x0A6458, which reads the
 *   map through a buffer pointer. func_0956C0 tests one bit of a packed grid
 *   and func_095620 writes one packed cell, both from base address 0 in this
 *   module. What the cell values and the progress checks of func_022210 and
 *   func_024828 stand for is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x094BD0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x094BD0 */
extern int D_00197EB0;

extern long long func_094E28(void);
extern int func_022210(unsigned int row, int column);
extern int func_024828(int offset, unsigned char mask);
extern int func_0956C0(unsigned short x, unsigned short y);
extern void func_095620(unsigned short x, unsigned short y, int val, int mode);

/* The multiplayer modules have no map buffers: func_095620 and func_0956C0 address the same maps from 0. */
static __inline__ unsigned char *TileMap(void)
{
    return 0;
}

static __inline__ int GetTile(unsigned short x, unsigned short y)
{
    unsigned char *map;
    int shift;

    if (x > 0x200 || y > 0x200)
        return 0;
    map = TileMap();
    if (map == 0)
        return 0;
    shift = (x & 1) ? 0 : 4;
    return (map[(y << 8) + (x >> 1)] & (0xF << shift)) >> shift;
}

int func_094BD0(void)
{
    unsigned short x;
    unsigned short y;
    int tile;
    int ice;
    int flag;
    int done;
    unsigned char hit;

    if (func_094E28() == 0) {
        return 0;
    }
    ice = func_022210(0x17, -1);
    flag = 0;
    if (func_024828(0x9C, 0xFF) != 0 || ice != 0) {
        flag = 1;
    }
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            hit = func_0956C0(x, y);
            tile = GetTile(x, y);
            if (D_00197EB0 == 4) {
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
                    func_095620(x, y, tile, 1);
                    continue;
                }
            }
            if (hit != 0) {
                if (tile == 5) {
                    tile = 0xE;
                }
                func_095620(x, y, tile, 1);
            } else if (ice != 0) {
                if (tile == 5) {
                    func_095620(x, y, 5, 1);
                }
            } else if (D_00197EB0 == 4 && flag && tile == 5) {
                func_095620(x, y, 0xD, 1);
            }
        }
    }
    return 1;
}
