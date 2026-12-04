/* LEVEL_16:0x0A7060 retained candidate.
 * GNU EE trial with division padding links 1400 of 1396 bytes here.
 * The first difference is at +0x1D4. Both ceilf calls retain their sites.
 * The named sprintf call moves from +0x508 to +0x50C. Revisit unsigned
 * float conversion and the spacing around the second division.
 */
typedef struct {
    int left, top, right, bottom;
} HudBounds;

typedef struct {
    unsigned char unknown00[0x18];
    unsigned int color;
} ProgressPanel;

typedef struct MultiplayerPlayer MultiplayerPlayer;

extern float D_001AA880[], D_001AA878[];
extern unsigned int D_001AA888[], D_001AA890[], D_001AA898[], D_001AA8A0[];
extern const char D_001C6E98[];

extern const float *func_0A3D48(int kind);
extern void func_097540(int index, const float *offset);
extern void func_09D198(int id, unsigned int color, float initial);
extern int func_09CDF8(unsigned int id, HudBounds *bounds, float initial);
extern void func_09DAF0(int id, int x, int y, int flags, unsigned int color,
                        float sx, float sy, float angle, float depth);
extern void func_09ABA0(short left, short top, short right, short bottom,
                        unsigned int color);
extern void func_09AC30(float sx, float sy, float depth,
                        short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern int func_096D70(const void *bounds);
extern int func_096D10(int *bounds);
extern void func_097360(int color);
extern void func_098E80(short x, short y, const char *text);
extern MultiplayerPlayer *func_112CE8(int index);
extern float ceilf(float value);
extern int sprintf(char *buffer, const char *format, ...);

void func_0A7060(int index, const ProgressPanel *input)
{
    HudBounds first, second;
    char text[64];
    int current, total, filled, next_right;
    unsigned int base, value, limit;
    float ratio;

    func_097540(index, func_0A3D48(2));
    func_09D198(0xF, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x48, &first, 0.0f);
    func_09DAF0(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09ABA0(first.left - 1, first.top - 1, first.right + 1, first.bottom + 2,
                0xA0202020);
    func_09ABA0(first.left, first.top, first.right, first.bottom, 0xFF000000);

    current = (int)ceilf(D_001AA880[index]);
    total = (int)ceilf(D_001AA878[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = (int)(ratio * (func_096D70(&first) - 2));
    if (D_001AA880[index] > 0.0f && filled < 2)
        filled = 2;

    func_09AC30(1.0f, 1.0f, 0.0f, first.left + 1, first.top,
                first.left + filled, first.bottom,
                0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    if (D_001AA878[index] < 100.0f)
        func_09ABA0(first.left + filled, first.top, first.right, first.bottom, 0x20000000);

    func_09CDF8(0x47, &second, 0.0f);
    func_09ABA0(second.left - 1, second.top - 1, second.right + 1, second.bottom + 2,
                0xA0202020);
    func_09ABA0(second.left, second.top, second.right, second.bottom, 0xFF000000);
    base = D_001AA888[index];
    value = D_001AA898[index];
    limit = D_001AA890[index];
    ratio = (float)(value - base) / ((float)(limit - base) + 0.0001f);
    next_right = second.left + (short)(int)(func_096D70(&second) * ratio);
    second.right = next_right == second.left ? next_right + 2 : next_right;
    func_09AC30(1.0f, 1.0f, 0.0f, second.left + 1, second.top,
                second.right - 1, second.bottom, D_001AA8A0[index], 0xFF60FFFF,
                D_001AA8A0[index], 0xFF60FFFF);

    func_09CDF8(0x49, &first, 0.0f);
    if (func_112CE8(index) != 0) {
        sprintf(text, D_001C6E98, current, total);
        func_097360(input->color);
        func_098E80(func_096D10(&first.left), first.bottom, text);
    }
}
