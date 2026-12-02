/* LEVEL_16:0x0AF148 retained candidate.
 * GNU EE trial with division padding links 984 of 992 bytes in LEVEL_16.
 * The first difference at +0x3C is in the first sprite's argument setup.
 * Compare constant lifetimes and the two rectangles with accepted HUD
 * draw bodies before retrying.
 */
typedef struct {
    int left, top, right, bottom;
} HudBounds;

typedef struct MultiplayerPlayer MultiplayerPlayer;

extern unsigned char *D_001A1AB4;
extern void func_097360(int color);
extern int func_096D10(int *bounds);
extern int func_09CDF8(unsigned int id, HudBounds *bounds, float initial);
extern void func_098E80(short x, short y, const char *text);
extern void func_0997E8(short x, short y, const char *text, float sx, float sy);
extern void func_098248(short x, short y, const char *text, float sx, float sy);
extern void func_099138(float sx, float sy, short x, short y, const char *text);
extern void func_09DAF0(int id, int x, int y, int flags, unsigned int color,
                        float sx, float sy, float angle, float depth);
extern void func_0AAE30(int x, int y);
extern void func_0A94B0(void *menu);
extern unsigned int func_0AC020(void);
extern MultiplayerPlayer *func_112CE8(int index);
extern void *func_1165C8(void *slot);
extern char *func_10F330(int key);
extern char D_001AC350[];
extern void func_096F20(HudBounds *bounds, int x, int y);
extern int func_096D70(int *bounds);
extern void func_09AC30(float sx, float sy, float depth,
                        short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);

void func_0AF148(void)
{
    HudBounds bounds, label;
    short x, y;
    int width;
    float max_volume = 255.0f;
    float text_scale = 0.75f;

    func_0A94B0(D_001AC350);
    func_09DAF0(0x3B6, 0, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_097360(-1);
    func_09CDF8(0x19A, &bounds, 0.0f);
    x = func_096D10(&bounds.left);
    y = bounds.bottom;
    func_098E80(x, y, func_10F330(0x309));

    func_09DAF0(0x52B, 0, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09CDF8(0x191, &bounds, 0.0f);
    func_096F20(&bounds, 1, 1);
    width = func_096D70(&bounds.left);
    ++bounds.left;
    bounds.right = bounds.left + (short)(int)(width * (*(int *)(D_001A1AB4 + 0x1C) / max_volume));
    func_09AC30(1.0f, 1.0f, 0.0f, bounds.left, bounds.top, bounds.right, bounds.bottom,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);

    func_09CDF8(0x19F, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    func_0997E8(x, y, func_10F330(0x1CA), text_scale, text_scale);

    func_09CDF8(0x1A2, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    func_098248(x, y, func_10F330(0x21B), text_scale, text_scale);

    func_09CDF8(0x18F, &bounds, 0.0f);
    if (*(int *)(D_001A1AB4 + 0x3C) == 4)
        bounds.left += 0x30;
    func_09CDF8(0x1A2, &label, 0.0f);
    x = func_096D10(&bounds.left);
    y = label.bottom;
    func_099138(text_scale, text_scale, x, y, func_10F330(0x302));

    func_09CDF8(0x197, &bounds, 0.0f);
    func_096F20(&bounds, 1, 1);
    width = func_096D70(&bounds.left);
    ++bounds.left;
    bounds.right = bounds.left + (short)(int)(width * (*(int *)(D_001A1AB4 + 0x18) / max_volume));
    func_09AC30(1.0f, 1.0f, 0.0f, bounds.left, bounds.top, bounds.right, bounds.bottom,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);

    func_0AAE30((int)func_1165C8(func_112CE8(func_0AC020())), -5);
}
