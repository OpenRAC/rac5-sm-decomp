/* RAC5 role
 * Symbol: func_0A7060
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against a highest amount, with a filled part
 *   at least two units wide when the amount is positive; the second bar
 *   shows how far a value lies between a lower and an upper threshold. When
 *   func_112CE8 returns an object for the index, a text with the two
 *   rounded amounts is centred on a third table rectangle.
 * Evidence: func_09CDF8 fills the rectangles for table ids 0x48, 0x47 and
 *   0x49, func_09ABA0 and func_09AC30 draw plain and shaded rectangles, and
 *   sprintf formats D_001C6E98 with the two amounts read from D_001AA880
 *   and D_001AA878. A neighbour function draws the same first gauge. What
 *   the three integer tables D_001AA888, D_001AA890 and D_001AA898 count is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A7060; 5 USA placements
 */

/* USA LEVEL_16.REL:0x0A7060, 1396 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1396 bytes; 27 differing words by position, 23 after alignment; first difference
 * +0x1D4. No matching credit.
 * Remaining difference: registers and order around the second bar. An unread check that the
 * ratio lies between 0.0 and 1.0 makes the body exact, but retail shows no instruction of
 * it (blocker 19). LEVEL_01:0x0B8020 is the same function in the single player modules.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_16:0x0A7060 -- draws a two-gauge progress panel: one bar for the current and highest amounts, one for the progress between two thresholds, and a "current / highest" label. */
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

extern float D_001AA880[];
extern float D_001AA878[];
extern int D_001AA888[];
extern int D_001AA890[];
extern int D_001AA898[];
extern unsigned int D_001AA8A0[];
extern char D_001C6E98[];

extern void *func_112CE8(int index);
extern float *func_0A3D48(int kind);
extern void func_097540(unsigned int mode, float *offset);
extern void func_09D198(int id, unsigned int color, float depth);
extern int func_09CDF8(unsigned int id, Rect *rect, float depth);
extern void func_09DAF0(int id, int a, int b, int c, unsigned int color, float sx, float sy, float x, float y);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern float ceilf(float value);
extern int func_096D70(Rect *rect);
extern int func_096D10(Rect *rect);
extern void func_09AC30(float sx, float sy, short x, short y, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern void func_097360(int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_098E80(short x, short y, char *text);

static inline void SetWidth(Rect *rect, short width)
{
    int right = rect->x + width;

    rect->right = rect->x != right ? right : right + 2;
}

void func_0A7060(int index, Panel *panel)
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

    func_097540(index, func_0A3D48(2));
    func_09D198(0x0f, 0xffffffff, 0.0f);
    func_09CDF8(0x48, &rect, 0.0f);
    func_09DAF0(0x48, 0, 0, 0, panel->color, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09ABA0(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020);
    func_09ABA0(rect.x, rect.y, rect.right, rect.bottom, 0xff000000);
    current = (int)ceilf(D_001AA880[index]);
    total = (int)ceilf(D_001AA878[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_096D70(&rect) - 2);
    if (D_001AA880[index] > 0.0f && filled < 2)
        filled = 2;
    func_09AC30(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
    if (D_001AA878[index] < 100.0f)
        func_09ABA0(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000);

    func_09CDF8(0x47, &bar, 0.0f);
    func_09ABA0(bar.x - 1, bar.y - 1, bar.right + 1, bar.bottom + 2, 0xa0202020);
    func_09ABA0(bar.x, bar.y, bar.right, bar.bottom, 0xff000000);
    value = D_001AA898[index];
    lo = D_001AA888[index];
    hi = D_001AA890[index];
    ratio = (float)(unsigned int)(value - lo) / ((float)(unsigned int)(hi - lo) + 0.0001f);
    SetWidth(&bar, func_096D70(&bar) * ratio);
    func_09AC30(1.0f, 1.0f, bar.x + 1, bar.y, bar.right - 1, bar.bottom,
                D_001AA8A0[index], 0xff60ffff, D_001AA8A0[index], 0xff60ffff, 0.0f);

    func_09CDF8(0x49, &rect, 0.0f);
    if (func_112CE8(index)) {
        sprintf(text, D_001C6E98, current, total);
        func_097360(panel->color);
        func_098E80(func_096D10(&rect), rect.bottom, text);
    }
}
