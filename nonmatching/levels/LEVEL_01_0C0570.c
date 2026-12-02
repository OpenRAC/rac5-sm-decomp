/* USA LEVEL_01.REL:0x0C0570, 512 bytes. Draws the menu text and labels with an optional saved-mode coordinate shift.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 516 linked bytes,
 * 67 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Recover the store/load widths and the lifetime of the 0.75 scale constant across the three drawing calls.
 */

struct Menu;
struct SaveStatus {
    char unknown[0x3c];
    int layout;
};

extern struct Menu D_001FEA20;
extern struct SaveStatus *D_001F3FAC;
extern void func_0AF400(int id, int align, int x, int y, unsigned int color,
                        float scale_x, float scale_y, float dx, float dy);
extern void func_0A8CA0(int color);
extern int func_0AE708(int id, int *bounds, float offset);
extern int func_0A8680(int *bounds);
extern char *func_1324B0(int id);
extern void func_0AA790(short x, short y, const char *text);
extern void func_0AB0F8(float sx, float sy, short x, short y, const char *text);
extern void func_0A9B58(float sx, float sy, short x, short y, const char *text);
extern void func_0AAA48(float sx, float sy, short x, short y, const char *text);
extern void func_0BA460(struct Menu *);

void func_0C0570(void)
{
    int bounds[4];
    short x, y;
    const char *text;
    int layout;

    func_0AF400(0x3ce, 0, 0, 0, 0xffffffffu, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A8CA0(-1);

    func_0AE708(0x1a9, bounds, 0.0f);
    x = func_0A8680(bounds);
    y = bounds[3];
    text = func_1324B0(0x1db);
    func_0AA790(x, y, text);

    func_0AF400(0x530, 0, 0, 0, 0xffffffffu, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AE708(0x1b2, bounds, 0.0f);
    x = bounds[2];
    y = bounds[3];
    text = func_1324B0(0x1ca);
    func_0AB0F8(0.75f, 0.75f, x, y, text);

    func_0AE708(0x1b5, bounds, 0.0f);
    y = bounds[3];
    x = bounds[0];
    text = func_1324B0(0x21b);
    func_0A9B58(0.75f, 0.75f, x, y, text);

    func_0AE708(0x1a4, bounds, 0.0f);
    layout = D_001F3FAC->layout;
    if (layout == 4 || layout == 1)
        bounds[0] += 0x30;
    x = func_0A8680(bounds);
    y = bounds[3];
    text = func_1324B0(0x302);
    func_0AAA48(0.75f, 0.75f, x, y, text);
    func_0BA460(&D_001FEA20);
}
