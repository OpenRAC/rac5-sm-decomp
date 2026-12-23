/* RAC5 role
 * Symbol: func_120778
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
 * Evidence: func_09A4C0 draws the background quad, func_0AA6F8 returns the
 *   current menu, func_10F9D0 a text and func_11E5F8 draws it with a table of
 *   icon ids. func_09C688 gives the bounds of a layout item and func_120550
 *   draws one badge. D_001BCCFC is the timer and D_001BCCF4 its full length.
 *   The meaning of the menu number 0x29 and of the entry 0x33F is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x120778; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x120778 */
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

extern float D_001BCCF4;
extern float D_001BCCFC;
extern int D_001BD0D0[];
extern int D_001BA3D0[], D_001BA3E0[], D_001BA3F0[], D_001BA400[];
extern Badge D_002E1A80[5];
extern int D_002E1F88;
extern char D_002E1F90[];
extern char D_002E1FA8[];

extern float cosf(float x);
extern void func_09A4C0(short left, short top, short right, short bottom, float sx, float sy, float z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern MenuEntry *func_0A8D30(void *menu);
extern int func_0AA6F8(void);
extern int *func_10F9D0(int id);
extern void func_11E5F8(int *text, int *icons, int mode, int *alternate);
extern void func_09CA28(int id, unsigned int color, float phase);
extern void func_0A8D88(void *menu);
extern void func_096BF0(unsigned int color);
extern int func_09C688(unsigned int id, void *bounds, float phase);
extern int func_0965A0(const void *bounds);
extern void func_0989C8(short x, short y, const char *text, float sx, float sy);
extern void func_120550(Badge *badge, unsigned short *bounds);
extern double func_197FA8(float value);
extern int func_197AD8(double a, double b);
extern double func_197548(double a, double b);
extern int func_197858(int, int);
extern int func_197CB8(int);

static __inline__ double Abs(double x)
{
    if (func_197AD8(x, 0.0) < 0)
        x = func_197548(0.0, x);
    return x;
}

static __inline__ unsigned int Gray(float level)
{
    int value = (int)(level * 255.0f);
    int pair = value | value << 8;

    return pair << 16 | pair;
}

void func_120778(void)
{
    Bounds bounds;
    MenuEntry *entry;
    int selected;
    unsigned int i;
    Badge *badge;

    func_09A4C0(0, 0, 480, 272, 1.0f, 1.0f, 0.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    selected = 0;
    entry = func_0A8D30(D_001BD0D0);
    if (entry && D_002E1F88 == 9)
        selected = entry->id == 0x33F;
    if (func_0AA6F8() == 0x29)
        func_11E5F8(func_10F9D0(0x6DB), selected ? D_001BA3E0 : D_001BA3D0, 1, 0);
    else
        func_11E5F8(func_10F9D0(0x6F5), selected ? D_001BA400 : D_001BA3F0, 1, 0);
    func_09CA28(24, 0xFFFFFFFF, 0.0f);
    func_0A8D88(D_001BD0D0);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0xA9, &bounds, 0.0f);
    func_0989C8(func_0965A0(&bounds), bounds.values[3], D_002E1F90, 1.0f, 1.0f);
    func_09C688(0xAB, &bounds, 0.0f);
    func_0989C8(func_0965A0(&bounds), bounds.values[3], D_002E1FA8, 1.0f, 1.0f);
    func_09C688(0xAE, &bounds, 0.0f);
    if (D_001BCCFC > 0.0f)
        D_001BCCFC -= 1.0f;
    else if (D_001BCCFC < 0.0f)
        D_001BCCFC += 1.0f;
    badge = D_002E1A80;
    for (i = 0; i < 5; i++, badge++) {
        float timer = D_001BCCFC;
        float level = 0.0f; /* FAKEMATCH: the first value is never read; it only decides which values stay in registers; without it the code is 4 bytes longer */

        if (timer != 0.0f) {
            float x = badge->x;
            float offset;

            if (timer > 0.0f)
                offset = (cosf(3.1415927f - timer * 3.1415927f / D_001BCCF4) + 1.0f) * 0.5f;
            else
                offset = -(cosf(3.1415927f - timer * -3.1415927f / D_001BCCF4) + 1.0f) * 0.5f;
            badge->x += offset * 0.15f;
            level = ((float (*)(double value))func_197CB8)(func_197548(1.0, ((double (*)(double a, double b))func_197858)(Abs(func_197FA8(badge->x - 0.1115f)), 0.30000001192092896)));
            badge->color = Gray(level);
            func_120550(badge, (unsigned short *)&bounds);
            badge->x = x;
        } else {
            func_120550(badge, (unsigned short *)&bounds);
        }
    }
}
