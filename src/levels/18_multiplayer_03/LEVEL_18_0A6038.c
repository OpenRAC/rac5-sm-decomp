/* RAC5 role
 * Symbol: func_0A6038
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against a highest amount, with a filled part at
 *   least two units wide when the amount is positive; the second bar shows how
 *   far a value lies between a lower and an upper threshold. When func_111AA0
 *   returns an object for the index, a text with the two rounded amounts is
 *   centered on a third table rectangle.
 * Evidence: func_09BE08 fills the rectangles for table ids 0x48, 0x47 and
 *   0x49, func_099BB0 and func_099C40 draw plain and shaded rectangles, and
 *   sprintf formats D_001C8418 with the two amounts read from D_001ABD00 and
 *   D_001ABCF8. A neighbour function draws the same first gauge. What the
 *   three integer tables D_001ABD08, D_001ABD10 and D_001ABD18 count is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A6038; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A6038 */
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

extern float D_001ABD00[];
extern float D_001ABCF8[];
extern int D_001ABD08[];
extern int D_001ABD10[];
extern int D_001ABD18[];
extern unsigned int D_001ABD20[];
extern char D_001C8418[];

extern void *func_111AA0(int index);
extern float *func_0A2D40(int kind);
extern void func_096550(unsigned int mode, float *offset);
extern void func_09C1A8(int id, unsigned int color, float depth);
extern int func_09BE08(unsigned int id, Rect *rect, float depth);
extern void func_09CB00(int id, int a, int b, int c, unsigned int color, float sx, float sy, float x, float y);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern float ceilf(float value);
extern int func_095D80(Rect *rect);
extern int func_095D20(Rect *rect);
extern void func_099C40(float sx, float sy, short x, short y, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern void func_096370(int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_097E90(short x, short y, char *text);

static inline float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

static inline void SetWidth(Rect *rect, short width)
{
    int right = rect->x + width;

    rect->right = rect->x != right ? right : right + 2;
}

void func_0A6038(int index, Panel *panel)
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

    func_096550(index, func_0A2D40(2));
    func_09C1A8(0x0f, 0xffffffff, 0.0f);
    func_09BE08(0x48, &rect, 0.0f);
    func_09CB00(0x48, 0, 0, 0, panel->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_099BB0(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020);
    func_099BB0(rect.x, rect.y, rect.right, rect.bottom, 0xff000000);
    current = (int)ceilf(D_001ABD00[index]);
    total = (int)ceilf(D_001ABCF8[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_095D80(&rect) - 2);
    if (D_001ABD00[index] > 0.0f && filled < 2)
        filled = 2;
    func_099C40(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
    if (D_001ABCF8[index] < 100.0f)
        func_099BB0(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000);

    func_09BE08(0x47, &bar, 0.0f);
    func_099BB0(bar.x - 1, bar.y - 1, bar.right + 1, bar.bottom + 2, 0xa0202020);
    func_099BB0(bar.x, bar.y, bar.right, bar.bottom, 0xff000000);
    value = D_001ABD18[index];
    lo = D_001ABD08[index];
    hi = D_001ABD10[index];
    ratio = (float)(unsigned int)(value - lo) / ((float)(unsigned int)(hi - lo) + 0.0001f);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    SetWidth(&bar, func_095D80(&bar) * ratio);
    func_099C40(1.0f, 1.0f, bar.x + 1, bar.y, bar.right - 1, bar.bottom,
                D_001ABD20[index], 0xff60ffff, D_001ABD20[index], 0xff60ffff, 0.0f);

    func_09BE08(0x49, &rect, 0.0f);
    if (func_111AA0(index)) {
        sprintf(text, D_001C8418, current, total);
        func_096370(panel->color);
        func_097E90(func_095D20(&rect), rect.bottom, text);
    }
}
