/* RAC5 role
 * Symbol: func_0915E0
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against a highest amount, with a filled part at
 *   least two units wide when the amount is positive; the second bar shows how
 *   far a value lies between a lower and an upper threshold. When func_0E5858
 *   returns an object for the index, a text with the two rounded amounts is
 *   centered on a third table rectangle.
 * Evidence: func_0874F0 fills the rectangles for table ids 0x48, 0x47 and
 *   0x49, func_085298 and func_085328 draw plain and shaded rectangles, and
 *   sprintf formats D_00127F18 with the two amounts read from D_0010CF60 and
 *   D_0010CF58. A neighbour function draws the same first gauge. What the
 *   three integer tables D_0010CF68, D_0010CF70 and D_0010CF78 count is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0915E0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0915E0 */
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

extern float D_0010CF60[];
extern float D_0010CF58[];
extern int D_0010CF68[];
extern int D_0010CF70[];
extern int D_0010CF78[];
extern unsigned int D_0010CF80[];
extern char D_00127F18[];

extern void *func_0E5858(int index);
extern float *func_08E3C0(int kind);
extern void func_081C38(unsigned int mode, float *offset);
extern void func_087890(int id, unsigned int color, float depth);
extern int func_0874F0(unsigned int id, Rect *rect, float depth);
extern void func_0881E8(int id, int a, int b, int c, unsigned int color, float sx, float sy, float x, float y);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern float ceilf(float value);
extern int func_081468(Rect *rect);
extern int func_081408(Rect *rect);
extern void func_085328(float sx, float sy, short x, short y, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern void func_081A58(int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_083578(short x, short y, char *text);

static inline float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

static inline void SetWidth(Rect *rect, short width)
{
    int right = rect->x + width;

    rect->right = rect->x != right ? right : right + 2;
}

void func_0915E0(int index, Panel *panel)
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

    func_081C38(index, func_08E3C0(2));
    func_087890(0x0f, 0xffffffff, 0.0f);
    func_0874F0(0x48, &rect, 0.0f);
    func_0881E8(0x48, 0, 0, 0, panel->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_085298(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020);
    func_085298(rect.x, rect.y, rect.right, rect.bottom, 0xff000000);
    current = (int)ceilf(D_0010CF60[index]);
    total = (int)ceilf(D_0010CF58[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_081468(&rect) - 2);
    if (D_0010CF60[index] > 0.0f && filled < 2)
        filled = 2;
    func_085328(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
    if (D_0010CF58[index] < 100.0f)
        func_085298(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000);

    func_0874F0(0x47, &bar, 0.0f);
    func_085298(bar.x - 1, bar.y - 1, bar.right + 1, bar.bottom + 2, 0xa0202020);
    func_085298(bar.x, bar.y, bar.right, bar.bottom, 0xff000000);
    value = D_0010CF78[index];
    lo = D_0010CF68[index];
    hi = D_0010CF70[index];
    ratio = (float)(unsigned int)(value - lo) / ((float)(unsigned int)(hi - lo) + 0.0001f);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    SetWidth(&bar, func_081468(&bar) * ratio);
    func_085328(1.0f, 1.0f, bar.x + 1, bar.y, bar.right - 1, bar.bottom,
                D_0010CF80[index], 0xff60ffff, D_0010CF80[index], 0xff60ffff, 0.0f);

    func_0874F0(0x49, &rect, 0.0f);
    if (func_0E5858(index)) {
        sprintf(text, D_00127F18, current, total);
        func_081A58(panel->color);
        func_083578(func_081408(&rect), rect.bottom, text);
    }
}
