/* USA LEVEL_01.REL:0x0B2C50, 676 bytes. Draws a slot's active frame, fill and optional caption.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 616 linked bytes,
 * 168 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Recover the signed-short coordinate lifetimes and the shared color and scale values across the drawing calls from the accepted caller and adjacent renderer.
 */

typedef struct {
    int unknown;
    unsigned int alpha;
    unsigned int color_left;
    unsigned int color_right;
    unsigned char show_caption;
    char unknown11[3];
    float fraction;
    int x, y;
} Bar;

extern Bar D_00327A18[];
extern void func_0AF400(int id, int align, int x, int y, unsigned int color,
                        float scale_x, float scale_y, float dx, float dy);
extern int func_0AE708(int id, int *bounds, float offset);
extern void func_0A87B0(int *bounds, int center);
extern void func_0A8800(int *bounds, int center);
extern int func_0A8680(int *bounds);
extern int func_0A86B0(char *bounds);
extern int func_0A86E0(int *bounds);
extern void func_0AC4B0(short left, short top, short right, short bottom, unsigned int color);
extern void func_0AC540(float sx, float sy, float sz, short x0, short y0, short x1, short y1,
                        unsigned int color0, unsigned int color1,
                        unsigned int color2, unsigned int color3);

void func_0B2C50(unsigned int index)
{
    Bar *bar = &D_00327A18[index];
    int bounds[4];
    int caption[4];
    int fill;
    int x, y;

    if (bar->alpha == 0)
        return;
    func_0AF400(0x486, 1, bar->x, bar->y,
                (bar->alpha << 24) | 0xffffffu, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AE708(0x40, bounds, 0.0f);
    func_0A87B0(bounds, bar->x);
    func_0A8800(bounds, bar->y);
    func_0AC4B0((short)bounds[0] - 1, (short)bounds[1] - 1,
                (short)bounds[2] + 1, (short)bounds[3] + 1,
                (bar->alpha << 24) | 0x202020u);
    func_0AC4B0(bounds[0], bounds[1], bounds[2], bounds[3], bar->alpha << 24);

    fill = (int)((float)func_0A86E0(bounds) * bar->fraction);
    if (bar->fraction > 0.0f) {
        unsigned int left = (bar->color_left & 0xffffffu) | (bar->alpha << 24);
        unsigned int right = (bar->color_right & 0xffffffu) | (bar->alpha << 24);
        func_0AC540(1.0f, 1.0f, 0.0f,
                    (short)bounds[0] + 1, bounds[1], (short)bounds[0] + fill,
                    (short)bounds[3] + 1, left, right, left, right);
    }
    if (bar->show_caption) {
        func_0AE708(0x3f, caption, 0.0f);
        func_0A87B0(caption, bounds[0] + fill);
        func_0A8800(caption, bar->y);
        x = func_0A8680(caption);
        y = func_0A86B0((char *)caption);
        func_0AF400(0x485, 1, x, y, (bar->alpha << 24) | 0xffffffu,
                    1.0f, 1.0f, 0.0f, 0.0f);
    }
}
