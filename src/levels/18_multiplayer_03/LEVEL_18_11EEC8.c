/* RAC5 role
 * Symbol: func_11EEC8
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
 * Evidence: func_099C40 draws the background quad, func_0A9DF8 returns the
 *   current menu, func_10DFE0 a text and func_11CD48 draws it with a table of
 *   icon ids. func_09BE08 gives the bounds of a layout item and func_11ECA0
 *   draws one badge. D_001BD004 is the timer and D_001BCFFC its full length.
 *   The meaning of the menu number 0x29 and of the entry 0x33F is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11EEC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11EEC8 */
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

extern float D_001BCFFC;
extern float D_001BD004;
extern int D_001BD3D8[];
extern int D_001BA6D8[], D_001BA6E8[], D_001BA6F8[], D_001BA708[];
extern Badge D_002E1C80[5];
extern int D_002E2188;
extern char D_002E2190[];
extern char D_002E21A8[];

extern float cosf(float x);
extern void func_099C40(short left, short top, short right, short bottom, float sx, float sy, float z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern MenuEntry *func_0A8430(void *menu);
extern int func_0A9DF8(void);
extern int *func_10DFE0(int id);
extern void func_11CD48(int *text, int *icons, int mode, int *alternate);
extern void func_09C1A8(int id, unsigned int color, float phase);
extern void func_0A8488(void *menu);
extern void func_096370(unsigned int color);
extern int func_09BE08(unsigned int id, void *bounds, float phase);
extern int func_095D20(const void *bounds);
extern void func_098148(short x, short y, const char *text, float sx, float sy);
extern void func_11ECA0(Badge *badge, unsigned short *bounds);
extern double func_198280(float value);
extern int func_197DB0(double a, double b);
extern double func_197820(double a, double b);
extern int func_197B30(int, int);
extern int func_197F90(int);

static __inline__ double Abs(double x)
{
    if (func_197DB0(x, 0.0) < 0)
        x = func_197820(0.0, x);
    return x;
}

static __inline__ unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair;
}

void func_11EEC8(void)
{
    Bounds bounds;
    MenuEntry *entry;
    int selected;
    unsigned int i;
    Badge *badge;

    func_099C40(0, 0, 480, 272, 1.0f, 1.0f, 0.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    selected = 0;
    entry = func_0A8430(D_001BD3D8);
    if (entry && D_002E2188 == 9)
        selected = entry->id == 0x33F;
    if (func_0A9DF8() == 0x29)
        func_11CD48(func_10DFE0(0x6DB), selected ? D_001BA6E8 : D_001BA6D8, 1, 0);
    else
        func_11CD48(func_10DFE0(0x6F5), selected ? D_001BA708 : D_001BA6F8, 1, 0);
    func_09C1A8(24, 0xFFFFFFFF, 0.0f);
    func_0A8488(D_001BD3D8);
    func_096370(0xFFFFFFFF);
    func_09BE08(0xA9, &bounds, 0.0f);
    func_098148(func_095D20(&bounds), bounds.values[3], D_002E2190, 1.0f, 1.0f);
    func_09BE08(0xAB, &bounds, 0.0f);
    func_098148(func_095D20(&bounds), bounds.values[3], D_002E21A8, 1.0f, 1.0f);
    func_09BE08(0xAE, &bounds, 0.0f);
    if (D_001BD004 > 0.0f)
        D_001BD004 -= 1.0f;
    else if (D_001BD004 < 0.0f)
        D_001BD004 += 1.0f;
    badge = D_002E1C80;
    for (i = 0; i < 5; i++, badge++) {
        float timer = D_001BD004;
        float level = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (timer != 0.0f) {
            float x = badge->x;
            float offset;

            if (timer > 0.0f)
                offset = (cosf(3.1415927f - timer * 3.1415927f / D_001BCFFC) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - timer * -3.1415927f / D_001BCFFC) + 1.0f) * 0.5f;
            badge->x += offset * 0.15f;
            level = ((float (*)(double value))func_197F90)(func_197820(1.0, ((double (*)(double a, double b))func_197B30)(Abs(func_198280(badge->x - 0.1115f)), 0.30000001192092896)));
            badge->color = Gray(level);
            func_11ECA0(badge, (unsigned short *)&bounds);
            badge->x = x;
        } else {
            func_11ECA0(badge, (unsigned short *)&bounds);
        }
    }
}
