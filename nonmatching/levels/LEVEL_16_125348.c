/* USA LEVEL_16.REL 0x125348, 616 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 580/616 bytes, 154 differing words, first at +0x0.
 * Reopen with the original four packed-coordinate stack objects and call
 * schedule. Both sprintf calls use the named import at shifted offsets.
 */

typedef union {
    unsigned int word;
    unsigned short coordinate;
} Coordinate;

extern int D_0019AEA0;
extern unsigned int D_001BD4C8[2];
extern int D_001BD4D0;
extern int D_001BD4D4;
extern char D_001D03E8[];
extern const Coordinate D_001D03F0[2];
extern const Coordinate D_001D03F8[2];
extern const Coordinate D_001D0400[2];
extern const Coordinate D_001D0408[2];
extern const unsigned int D_001D0410[2];
extern const Coordinate D_001D0418[2];
extern const Coordinate D_001D0420[2];
extern void func_097360(unsigned int color);
extern void func_097540(int player, void *viewport);
extern void func_099138(short x, short y, const unsigned char *text, float scale_x, float scale_y);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09BBC8(int index, short a, short b, unsigned short c, unsigned short d,
                         int color);
extern void func_09DAF0(int id, int x, int y, int mode, unsigned int color,
                         float scale_x, float scale_y, float angle_x, float angle_y);
extern int func_112E00(void);
extern int sprintf(char *text, const char *format, ...);

void func_125348(void)
{
    char number[32];
    int player;
    unsigned int index;

    if (func_112E00() != 2)
        return;
    player = D_0019AEA0;
    if (D_001BD4C8[player] == 0)
        return;

    func_097540(player, 0);
    func_09DAF0(0x55C, 0, 0, 0, (D_001BD4C8[player] << 24) | 0xFFFFFFu,
                1.0f, 1.0f, 0.0f, 0.0f);

    for (index = 0; index < 2; ++index) {
        Coordinate left = D_001D03F0[index];
        Coordinate top = D_001D0400[index];
        Coordinate right = D_001D03F8[index];
        Coordinate bottom = D_001D0408[index];
        func_09ABA0(left.coordinate - 2, top.coordinate - 2, right.coordinate + 2,
                    bottom.coordinate + 2,
                    (D_001D0410[index] & 0xFFFFFFu) | (D_001BD4C8[index] << 24));
    }

    func_09BBC8(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFFu);
    func_097360(0xFFFFFFFFu);
    sprintf(number, D_001D03E8, D_001BD4D0);
    func_099138((short)D_001D0418[0].coordinate, (short)D_001D0420[0].coordinate,
                (const unsigned char *)number, 1.0f, 1.0f);
    sprintf(number, D_001D03E8, D_001BD4D4);
    func_099138((short)D_001D0418[1].coordinate, (short)D_001D0420[1].coordinate,
                (const unsigned char *)number, 1.0f, 1.0f);
    func_097360(0xFFFFFFFFu);
}
