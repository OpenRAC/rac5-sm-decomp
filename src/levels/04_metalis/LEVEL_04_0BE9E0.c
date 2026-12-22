/* RAC5 role
 * Symbol: func_0BE9E0
 * Name: LayOutTextField
 * Kind: descriptive
 * Subsystem: HUD / Text panel
 * Confidence: high
 * Behavior: Measures the text of one field and stores its length. Texts
 *   longer than 248 units use the wide frame and are clamped to 248, others
 *   use the normal frame. It then sets the text panel of the field to the
 *   rectangle of the chosen layout slot, gives it margins of 4, attaches the
 *   text and centers its left and right edges around x 240 for the measured
 *   length, rounding up odd lengths. Last it sets the panel offset to the
 *   negated bottom of the rectangle.
 * Evidence: func_0AEAC8 measures a text, func_0BE9D0 tests the length
 *   against 248, func_0B3958 reads a layout rectangle and func_0B0630
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00342F48 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BE9E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BE9E0 */
typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct Panel {
    int left;
    int top;
    int right;
    int bottom;
    short leftMargin;
    short rightMargin;
    char *text;
    char pad18[8];
    unsigned int flags;
    char pad24[0x30];
} Panel;

extern unsigned int D_00215CE8[];
extern int D_00215E80[];
extern int D_00215E88[];
extern int D_00215E90[];
extern char D_00342F48[][256];
extern Panel D_00343148[];
extern Rect D_003431F0[];

extern unsigned int func_0AEAC8(const char *text);
extern int func_0BE9D0(unsigned int length);
extern int func_0B3958(unsigned int id, Rect *out, float f);
extern int func_0AD890(Rect *r);
extern int func_0AD8C0(Rect *r);
extern int func_0AD8F0(Rect *r);
extern int func_0AD9A8(Rect *r);
extern void func_0B0630(Panel *p, short x, short y, short width, short height, int color);
extern void func_0B0740(Panel *p, int y);

void func_0BE9E0(int index)
{
    unsigned int half;

    D_00215CE8[index] = func_0AEAC8(D_00342F48[index]);
    switch (func_0BE9D0(D_00215CE8[index] + 8)) {
    case 1:
        D_00215E80[index] = 0x4A6;
        D_00215E88[index] = 0x4A8;
        D_00215E90[index] = 0x7A;
        D_00215CE8[index] = 248;
        break;
    case 0:
    default:
        D_00215E80[index] = 0x4A5;
        D_00215E88[index] = 0x4A7;
        D_00215E90[index] = 0x79;
        break;
    }
    func_0B3958(D_00215E90[index], &D_003431F0[index], 0.0f);
    func_0B0630(&D_00343148[index], func_0AD890(&D_003431F0[index]), func_0AD8C0(&D_003431F0[index]), func_0AD8F0(&D_003431F0[index]), func_0AD9A8(&D_003431F0[index]), 0x60402020);
    D_00343148[index].rightMargin = D_00343148[index].leftMargin = 4;
    D_00343148[index].text = D_00342F48[index];
    D_00343148[index].flags |= 3;
    half = (D_00215CE8[index] + 1) / 2;
    D_00343148[index].left = 240 - D_00343148[index].leftMargin;
    D_00343148[index].left -= half;
    D_00343148[index].right = 240 + D_00343148[index].rightMargin;
    D_00343148[index].right = half + D_00343148[index].right;
    if (D_00215CE8[index] & 1)
        D_00343148[index].right++;
    func_0B0740(&D_00343148[index], -D_003431F0[index].bottom);
}
