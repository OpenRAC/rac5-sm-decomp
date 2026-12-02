/* LEVEL_16:0x0AF9F8 retained candidate.
 * The pinned compiler links 556 of 548 bytes in LEVEL_16. It first
 * differs at +0x00 and keeps an additional saved floating register.
 * Compare how adjacent HUD draws materialize repeated constants.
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
extern char D_001ACA98[];

void func_0AF9F8(void)
{
    HudBounds bounds;
    short x, y;

    func_09DAF0(0x3CE, 0, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_097360(-1);
    func_09CDF8(0x1A9, &bounds, 0.0f);
    x = func_096D10(&bounds.left);
    y = bounds.bottom;
    func_098E80(x, y, func_10F330(0x1DB));

    func_09DAF0(0x530, 0, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09CDF8(0x1B2, &bounds, 0.0f);
    x = bounds.right;
    y = bounds.bottom;
    func_0997E8(x, y, func_10F330(0x1CA), 0.75f, 0.75f);

    func_09CDF8(0x1B5, &bounds, 0.0f);
    x = bounds.left;
    y = bounds.bottom;
    func_098248(x, y, func_10F330(0x21B), 0.75f, 0.75f);

    func_09CDF8(0x1A4, &bounds, 0.0f);
    if (*(int *)(D_001A1AB4 + 0x3C) == 4 || *(int *)(D_001A1AB4 + 0x3C) == 1)
        bounds.left += 0x30;
    x = func_096D10(&bounds.left);
    y = bounds.bottom;
    func_099138(0.75f, 0.75f, x, y, func_10F330(0x302));

    func_0A94B0(D_001ACA98);
    func_0AAE30((int)func_1165C8(func_112CE8(func_0AC020())), -12);
}
