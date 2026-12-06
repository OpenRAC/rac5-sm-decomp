/* LEVEL_20:0x080820 -- placement copy of LEVEL_16_096128.c: stores a nibble into a packed byte map at the given column and row when the map is available, the coordinates are in range and the mode is not 3. */
extern long long func_080028(void);
void func_080820(unsigned short x, unsigned short y, int val, int mode)
{
    unsigned char *p;
    int shift;
    unsigned char mask;
    if (func_080028() != 0 && x < 0x201 && y < 0x201 && mode != 3) {
        shift = (x & 1) ? 0 : 4;
        mask = 0xF << shift;
        p = (unsigned char *)((y << 8) + (x >> 1));
        val <<= shift;
        *p = (*p & ~mask) | val;
    }
}
