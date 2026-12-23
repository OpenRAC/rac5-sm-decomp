/* RAC5 role
 * Symbol: func_0A65A0
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against a highest amount, with a filled part at
 *   least two units wide when the amount is positive; the second bar shows how
 *   far a value lies between a lower and an upper threshold. When func_112478
 *   returns an object for the index, a text with the two rounded amounts is
 *   centered on a third table rectangle.
 * Evidence: func_09C2F0 fills the rectangles for table ids 0x48, 0x47 and
 *   0x49, func_09A098 and func_09A128 draw plain and shaded rectangles, and
 *   sprintf formats D_001BA318 with the two amounts read from D_0019DE80 and
 *   D_0019DE78. A neighbour function draws the same first gauge. What the
 *   three integer tables D_0019DE88, D_0019DE90 and D_0019DE98 count is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A65A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A65A0 */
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

extern float D_0019DE80[];
extern float D_0019DE78[];
extern int D_0019DE88[];
extern int D_0019DE90[];
extern int D_0019DE98[];
extern unsigned int D_0019DEA0[];
extern char D_001BA318[];

extern void *func_112478(int index);
extern float *func_0A3228(int kind);
extern void func_096A38(unsigned int mode, float *offset);
extern void func_09C690(int id, unsigned int color, float depth);
extern int func_09C2F0(unsigned int id, Rect *rect, float depth);
extern void func_09CFE8(int id, int a, int b, int c, unsigned int color, float sx, float sy, float x, float y);
extern void func_09A098(short x, short y, short right, short bottom, unsigned int color);
extern float ceilf(float value);
extern int func_096268(Rect *rect);
extern int func_096208(Rect *rect);
extern void func_09A128(float sx, float sy, short x, short y, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern void func_096858(int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_098378(short x, short y, char *text);

static inline float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

static inline void SetWidth(Rect *rect, short width)
{
    int right = rect->x + width;

    rect->right = rect->x != right ? right : right + 2;
}

void func_0A65A0(int index, Panel *panel)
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

    func_096A38(index, func_0A3228(2));
    func_09C690(0x0f, 0xffffffff, 0.0f);
    func_09C2F0(0x48, &rect, 0.0f);
    func_09CFE8(0x48, 0, 0, 0, panel->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09A098(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020);
    func_09A098(rect.x, rect.y, rect.right, rect.bottom, 0xff000000);
    current = (int)ceilf(D_0019DE80[index]);
    total = (int)ceilf(D_0019DE78[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_096268(&rect) - 2);
    if (D_0019DE80[index] > 0.0f && filled < 2)
        filled = 2;
    func_09A128(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
    if (D_0019DE78[index] < 100.0f)
        func_09A098(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000);

    func_09C2F0(0x47, &bar, 0.0f);
    func_09A098(bar.x - 1, bar.y - 1, bar.right + 1, bar.bottom + 2, 0xa0202020);
    func_09A098(bar.x, bar.y, bar.right, bar.bottom, 0xff000000);
    value = D_0019DE98[index];
    lo = D_0019DE88[index];
    hi = D_0019DE90[index];
    ratio = (float)(unsigned int)(value - lo) / ((float)(unsigned int)(hi - lo) + 0.0001f);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    SetWidth(&bar, func_096268(&bar) * ratio);
    func_09A128(1.0f, 1.0f, bar.x + 1, bar.y, bar.right - 1, bar.bottom,
                D_0019DEA0[index], 0xff60ffff, D_0019DEA0[index], 0xff60ffff, 0.0f);

    func_09C2F0(0x49, &rect, 0.0f);
    if (func_112478(index)) {
        sprintf(text, D_001BA318, current, total);
        func_096858(panel->color);
        func_098378(func_096208(&rect), rect.bottom, text);
    }
}
