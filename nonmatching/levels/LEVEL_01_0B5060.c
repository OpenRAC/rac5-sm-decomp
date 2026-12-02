/* USA LEVEL_01.REL:0x0B5060, 396 bytes. Draws two labels and their backing rectangle for an enabled overlay slot.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 400 linked bytes,
 * 82 differing words by position, first differing byte +0x10.
 * Reopen when the next source hypothesis can be tested. Recover the literal's lifetime across the two label calls.
 */

extern int D_001FC668[];
extern unsigned int D_001FC6A0[];
extern const char *D_001FC690[];

extern void func_0A8E80(int mode, float *offset);
extern int func_0AE708(int id, int *bounds, float offset);
extern int func_0A8680(int *bounds);
extern int func_0A86B0(char *bounds);
extern void func_0AC4B0(short left, short top, short right, short bottom, unsigned int color);
extern void func_0A8CA0(int color);
extern void func_0AA790(short x, short y, const char *text);
extern void func_0AF400(int id, int align, int x, int y, unsigned int color,
                        float scale_x, float scale_y, float dx, float dy);

void func_0B5060(int index)
{
    int bounds[4];
    int x, y;
    unsigned int half_width;

    if (D_001FC668[index] == 0)
        return;

    func_0A8E80(index, 0);
    func_0AE708(0x7f, bounds, 0.0f);
    x = func_0A8680(bounds);
    bounds[1]--;
    bounds[3]++;
    half_width = D_001FC6A0[index] >> 1;
    bounds[2] = x + half_width + 4;
    bounds[0] = x - half_width - 4;
    func_0AC4B0(bounds[0], bounds[1], bounds[2], bounds[3], 0x80404040);

    func_0A8CA0(-1);
    x = func_0A8680(bounds);
    func_0AA790(x, bounds[3] - 3, D_001FC690[index]);
    y = func_0A86B0((char *)bounds);
    func_0AF400(0x4a9, 1, bounds[0], y, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    y = func_0A86B0((char *)bounds);
    func_0AF400(0x4aa, 1, bounds[2], y, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
}
