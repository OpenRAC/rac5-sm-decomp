/* RAC5 role
 * Symbol: func_11F838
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
 * Evidence: func_09A128 draws the background quad, func_0AA360 returns the
 *   current menu, func_10E8A8 a text and func_11D6B8 draws it with a table of
 *   icon ids. func_09C2F0 gives the bounds of a layout item and func_11F610
 *   draws one badge. D_001AF17C is the timer and D_001AF174 its full length.
 *   The meaning of the menu number 0x29 and of the entry 0x33F is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11F838; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11F838 */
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

extern float D_001AF174;
extern float D_001AF17C;
extern int D_001AF550[];
extern int D_001AC850[], D_001AC860[], D_001AC870[], D_001AC880[];
extern Badge D_002D2C00[5];
extern int D_002D3108;
extern char D_002D3110[];
extern char D_002D3128[];

extern float cosf(float x);
extern void func_09A128(short left, short top, short right, short bottom, float sx, float sy, float z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern MenuEntry *func_0A8998(void *menu);
extern int func_0AA360(void);
extern int *func_10E8A8(int id);
extern void func_11D6B8(int *text, int *icons, int mode, int *alternate);
extern void func_09C690(int id, unsigned int color, float phase);
extern void func_0A89F0(void *menu);
extern void func_096858(unsigned int color);
extern int func_09C2F0(unsigned int id, void *bounds, float phase);
extern int func_096208(const void *bounds);
extern void func_098630(short x, short y, const char *text, float sx, float sy);
extern void func_11F610(Badge *badge, unsigned short *bounds);
extern double func_18A428(float value);
extern int func_189F58(double a, double b);
extern double func_1899C8(double a, double b);
extern int func_189CD8(int, int);
extern int func_18A138(int);

static __inline__ double Abs(double x)
{
    if (func_189F58(x, 0.0) < 0)
        x = func_1899C8(0.0, x);
    return x;
}

static __inline__ unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair;
}

void func_11F838(void)
{
    Bounds bounds;
    MenuEntry *entry;
    int selected;
    unsigned int i;
    Badge *badge;

    func_09A128(0, 0, 480, 272, 1.0f, 1.0f, 0.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    selected = 0;
    entry = func_0A8998(D_001AF550);
    if (entry && D_002D3108 == 9)
        selected = entry->id == 0x33F;
    if (func_0AA360() == 0x29)
        func_11D6B8(func_10E8A8(0x6DB), selected ? D_001AC860 : D_001AC850, 1, 0);
    else
        func_11D6B8(func_10E8A8(0x6F5), selected ? D_001AC880 : D_001AC870, 1, 0);
    func_09C690(24, 0xFFFFFFFF, 0.0f);
    func_0A89F0(D_001AF550);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0xA9, &bounds, 0.0f);
    func_098630(func_096208(&bounds), bounds.values[3], D_002D3110, 1.0f, 1.0f);
    func_09C2F0(0xAB, &bounds, 0.0f);
    func_098630(func_096208(&bounds), bounds.values[3], D_002D3128, 1.0f, 1.0f);
    func_09C2F0(0xAE, &bounds, 0.0f);
    if (D_001AF17C > 0.0f)
        D_001AF17C -= 1.0f;
    else if (D_001AF17C < 0.0f)
        D_001AF17C += 1.0f;
    badge = D_002D2C00;
    for (i = 0; i < 5; i++, badge++) {
        float timer = D_001AF17C;
        float level = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (timer != 0.0f) {
            float x = badge->x;
            float offset;

            if (timer > 0.0f)
                offset = (cosf(3.1415927f - timer * 3.1415927f / D_001AF174) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - timer * -3.1415927f / D_001AF174) + 1.0f) * 0.5f;
            badge->x += offset * 0.15f;
            level = ((float (*)(double value))func_18A138)(func_1899C8(1.0, ((double (*)(double a, double b))func_189CD8)(Abs(func_18A428(badge->x - 0.1115f)), 0.30000001192092896)));
            badge->color = Gray(level);
            func_11F610(badge, (unsigned short *)&bounds);
            badge->x = x;
        } else {
            func_11F610(badge, (unsigned short *)&bounds);
        }
    }
}
