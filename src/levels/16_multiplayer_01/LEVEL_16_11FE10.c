/* RAC5 role
 * Symbol: func_11FE10
 * Name: DrawBadgeSelection
 * Kind: inferred
 * Subsystem: Menu / Drawing
 * Confidence: medium
 * Behavior: Draws a menu screen with five badges. It fills the background,
 *   draws one of four titles depending on the open menu and on the selected
 *   entry, and draws two labels at their layout positions. The scroll timer
 *   moves one step toward zero. While it is not zero each badge is drawn
 *   shifted along a cosine curve and faded by its distance from the center,
 *   and its position is restored afterwards; otherwise the badges are drawn as
 *   they are.
 * Evidence: func_09AC30 draws the background quad, func_0AAE20 returns the
 *   current menu, func_10F330 a text and func_11DC90 draws it with a table of
 *   icon ids. func_09CDF8 gives the bounds of a layout item and func_11FBE8
 *   draws one badge. D_001BBB84 is the timer and D_001BBB7C its full length.
 *   The meaning of the menu number 0x29 and of the entry 0x33F is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11FE10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11FE10 */
typedef struct {
    char pad_00[0x8C];
    float x;
    char pad_90[0x10];
    unsigned int color;
    char pad_A4[0x5C];
} Badge;

typedef struct {
    int values[4];
} Bounds;

typedef struct {
    int field_00;
    int id;
} MenuEntry;

extern float D_001BBB7C;
extern float D_001BBB84;
extern int D_001BBF58[];
extern int D_001B9258[], D_001B9268[], D_001B9278[], D_001B9288[];
extern Badge D_002E1900[5];
extern int D_002E1E08;
extern char D_002E1E10[];
extern char D_002E1E28[];

extern float cosf(float x);
extern void func_09AC30(short left, short top, short right, short bottom, float sx, float sy, float z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern MenuEntry *func_0A9458(void *menu);
extern int func_0AAE20(void);
extern int *func_10F330(int id);
extern void func_11DC90(int *text, int *icons, int mode, int *alternate);
extern void func_09D198(int id, unsigned int color, float phase);
extern void func_0A94B0(void *menu);
extern void func_097360(unsigned int color);
extern int func_09CDF8(unsigned int id, void *bounds, float phase);
extern int func_096D10(const void *bounds);
extern void func_099138(short x, short y, const char *text, float sx, float sy);
extern void func_11FBE8(Badge *badge, unsigned short *bounds);
extern double func_196DE0(float value);
extern int func_196910(double a, double b);
extern double func_196380(double a, double b);
extern int func_196690(int, int);
extern int func_196AF0(int);

static __inline__ double Abs(double x)
{
    if (func_196910(x, 0.0) < 0)
        x = func_196380(0.0, x);
    return x;
}

static __inline__ unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair;
}

void func_11FE10(void)
{
    Bounds bounds;
    MenuEntry *entry;
    int selected;
    unsigned int i;
    Badge *badge;

    func_09AC30(0, 0, 480, 272, 1.0f, 1.0f, 0.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    selected = 0;
    entry = func_0A9458(D_001BBF58);
    if (entry && D_002E1E08 == 9)
        selected = entry->id == 0x33F;
    if (func_0AAE20() == 0x29)
        func_11DC90(func_10F330(0x6DB), selected ? D_001B9268 : D_001B9258, 1, 0);
    else
        func_11DC90(func_10F330(0x6F5), selected ? D_001B9288 : D_001B9278, 1, 0);
    func_09D198(24, 0xFFFFFFFF, 0.0f);
    func_0A94B0(D_001BBF58);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0xA9, &bounds, 0.0f);
    func_099138(func_096D10(&bounds), bounds.values[3], D_002E1E10, 1.0f, 1.0f);
    func_09CDF8(0xAB, &bounds, 0.0f);
    func_099138(func_096D10(&bounds), bounds.values[3], D_002E1E28, 1.0f, 1.0f);
    func_09CDF8(0xAE, &bounds, 0.0f);
    if (D_001BBB84 > 0.0f)
        D_001BBB84 -= 1.0f;
    else if (D_001BBB84 < 0.0f)
        D_001BBB84 += 1.0f;
    badge = D_002E1900;
    for (i = 0; i < 5; i++, badge++) {
        float timer = D_001BBB84;
        float level = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (timer != 0.0f) {
            float x = badge->x;
            float offset;

            if (timer > 0.0f)
                offset = (cosf(3.1415927f - timer * 3.1415927f / D_001BBB7C) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - timer * -3.1415927f / D_001BBB7C) + 1.0f) * 0.5f;
            badge->x += offset * 0.15f;
            level = ((float (*)(double value))func_196AF0)(func_196380(1.0, ((double (*)(double a, double b))func_196690)(Abs(func_196DE0(badge->x - 0.1115f)), 0.30000001192092896)));
            badge->color = Gray(level);
            func_11FBE8(badge, (unsigned short *)&bounds);
            badge->x = x;
        } else {
            func_11FBE8(badge, (unsigned short *)&bounds);
        }
    }
}
