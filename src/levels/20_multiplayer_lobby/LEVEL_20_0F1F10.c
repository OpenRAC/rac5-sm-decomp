/* RAC5 role
 * Symbol: func_0F1F10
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
 * Evidence: func_085328 draws the background quad, func_095350 returns the
 *   current menu, func_0E2118 a text and func_0EFD90 draws it with a table of
 *   icon ids. func_0874F0 gives the bounds of a layout item and func_0F1CE8
 *   draws one badge. D_0011E224 is the timer and D_0011E21C its full length.
 *   The meaning of the menu number 0x29 and of the entry 0x33F is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F1F10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F1F10 */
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

extern float D_0011E21C;
extern float D_0011E224;
extern int D_0011E5F8[];
extern int D_0011B8F8[], D_0011B908[], D_0011B918[], D_0011B928[];
extern Badge D_00204E40[5];
extern int D_00205348;
extern char D_00205350[];
extern char D_00205368[];

extern float cosf(float x);
extern void func_085328(short left, short top, short right, short bottom, float sx, float sy, float z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern MenuEntry *func_093988(void *menu);
extern int func_095350(void);
extern int *func_0E2118(int id);
extern void func_0EFD90(int *text, int *icons, int mode, int *alternate);
extern void func_087890(int id, unsigned int color, float phase);
extern void func_0939E0(void *menu);
extern void func_081A58(unsigned int color);
extern int func_0874F0(unsigned int id, void *bounds, float phase);
extern int func_081408(const void *bounds);
extern void func_083830(short x, short y, const char *text, float sx, float sy);
extern void func_0F1CE8(Badge *badge, unsigned short *bounds);
extern double func_0F9510(float value);
extern int func_0F9040(double a, double b);
extern double func_0F8AB0(double a, double b);
extern int func_0F8DC0(int, int);
extern int func_0F9220(int);

static __inline__ double Abs(double x)
{
    if (func_0F9040(x, 0.0) < 0)
        x = func_0F8AB0(0.0, x);
    return x;
}

static __inline__ unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair;
}

void func_0F1F10(void)
{
    Bounds bounds;
    MenuEntry *entry;
    int selected;
    unsigned int i;
    Badge *badge;

    func_085328(0, 0, 480, 272, 1.0f, 1.0f, 0.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    selected = 0;
    entry = func_093988(D_0011E5F8);
    if (entry && D_00205348 == 9)
        selected = entry->id == 0x33F;
    if (func_095350() == 0x29)
        func_0EFD90(func_0E2118(0x6DB), selected ? D_0011B908 : D_0011B8F8, 1, 0);
    else
        func_0EFD90(func_0E2118(0x6F5), selected ? D_0011B928 : D_0011B918, 1, 0);
    func_087890(24, 0xFFFFFFFF, 0.0f);
    func_0939E0(D_0011E5F8);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0xA9, &bounds, 0.0f);
    func_083830(func_081408(&bounds), bounds.values[3], D_00205350, 1.0f, 1.0f);
    func_0874F0(0xAB, &bounds, 0.0f);
    func_083830(func_081408(&bounds), bounds.values[3], D_00205368, 1.0f, 1.0f);
    func_0874F0(0xAE, &bounds, 0.0f);
    if (D_0011E224 > 0.0f)
        D_0011E224 -= 1.0f;
    else if (D_0011E224 < 0.0f)
        D_0011E224 += 1.0f;
    badge = D_00204E40;
    for (i = 0; i < 5; i++, badge++) {
        float timer = D_0011E224;
        float level = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (timer != 0.0f) {
            float x = badge->x;
            float offset;

            if (timer > 0.0f)
                offset = (cosf(3.1415927f - timer * 3.1415927f / D_0011E21C) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - timer * -3.1415927f / D_0011E21C) + 1.0f) * 0.5f;
            badge->x += offset * 0.15f;
            level = ((float (*)(double value))func_0F9220)(func_0F8AB0(1.0, ((double (*)(double a, double b))func_0F8DC0)(Abs(func_0F9510(badge->x - 0.1115f)), 0.30000001192092896)));
            badge->color = Gray(level);
            func_0F1CE8(badge, (unsigned short *)&bounds);
            badge->x = x;
        } else {
            func_0F1CE8(badge, (unsigned short *)&bounds);
        }
    }
}
