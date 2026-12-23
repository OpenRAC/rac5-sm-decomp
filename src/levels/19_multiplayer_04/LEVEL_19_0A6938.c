/* RAC5 role
 * Symbol: func_0A6938
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against a highest amount, with a filled part at
 *   least two units wide when the amount is positive; the second bar shows how
 *   far a value lies between a lower and an upper threshold. When func_113490
 *   returns an object for the index, a text with the two rounded amounts is
 *   centered on a third table rectangle.
 * Evidence: func_09C688 fills the rectangles for table ids 0x48, 0x47 and
 *   0x49, func_09A430 and func_09A4C0 draw plain and shaded rectangles, and
 *   sprintf formats D_001C8098 with the two amounts read from D_001ABA00 and
 *   D_001AB9F8. A neighbour function draws the same first gauge. What the
 *   three integer tables D_001ABA08, D_001ABA10 and D_001ABA18 count is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A6938; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A6938 */
typedef struct {
    int x;
    int y;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad_00[0x18];
    unsigned int color;
} Panel;

extern float D_001ABA00[];
extern float D_001AB9F8[];
extern int D_001ABA08[];
extern int D_001ABA10[];
extern int D_001ABA18[];
extern unsigned int D_001ABA20[];
extern char D_001C8098[];

extern void *func_113490(int index);
extern float *func_0A35C0(int kind);
extern void func_096DD0(unsigned int mode, float *offset);
extern void func_09CA28(int id, unsigned int color, float depth);
extern int func_09C688(unsigned int id, Rect *rect, float depth);
extern void func_09D380(int id, int a, int b, int c, unsigned int color, float sx, float sy, float x, float y);
extern void func_09A430(short x, short y, short right, short bottom, unsigned int color);
extern float ceilf(float value);
extern int func_096600(Rect *rect);
extern int func_0965A0(Rect *rect);
extern void func_09A4C0(float sx, float sy, short x, short y, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern void func_096BF0(int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_098710(short x, short y, char *text);

static inline float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

static inline void SetWidth(Rect *rect, short width)
{
    int right = rect->x + width;

    rect->right = rect->x != right ? right : right + 2;
}

void func_0A6938(int index, Panel *panel)
{
    Rect rect;
    Rect bar;
    char text[64];
    int current;
    int total;
    int filled;
    int lo;
    int hi;
    int value;
    float ratio;

    func_096DD0(index, func_0A35C0(2));
    func_09CA28(0x0f, 0xffffffff, 0.0f);
    func_09C688(0x48, &rect, 0.0f);
    func_09D380(0x48, 0, 0, 0, panel->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09A430(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020);
    func_09A430(rect.x, rect.y, rect.right, rect.bottom, 0xff000000);
    current = (int)ceilf(D_001ABA00[index]);
    total = (int)ceilf(D_001AB9F8[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_096600(&rect) - 2);
    if (D_001ABA00[index] > 0.0f && filled < 2)
        filled = 2;
    func_09A4C0(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
    if (D_001AB9F8[index] < 100.0f)
        func_09A430(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000);

    func_09C688(0x47, &bar, 0.0f);
    func_09A430(bar.x - 1, bar.y - 1, bar.right + 1, bar.bottom + 2, 0xa0202020);
    func_09A430(bar.x, bar.y, bar.right, bar.bottom, 0xff000000);
    value = D_001ABA18[index];
    lo = D_001ABA08[index];
    hi = D_001ABA10[index];
    ratio = (float)(unsigned int)(value - lo) / ((float)(unsigned int)(hi - lo) + 0.0001f);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    SetWidth(&bar, func_096600(&bar) * ratio);
    func_09A4C0(1.0f, 1.0f, bar.x + 1, bar.y, bar.right - 1, bar.bottom,
                D_001ABA20[index], 0xff60ffff, D_001ABA20[index], 0xff60ffff, 0.0f);

    func_09C688(0x49, &rect, 0.0f);
    if (func_113490(index)) {
        sprintf(text, D_001C8098, current, total);
        func_096BF0(panel->color);
        func_098710(func_0965A0(&rect), rect.bottom, text);
    }
}
