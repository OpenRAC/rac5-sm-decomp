/* RAC5 role
 * Symbol: func_0A7228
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
 * Evidence: func_096F78 measures a text, func_0A7218 tests the length
 *   against 248, func_09BE08 reads a layout rectangle and func_098AE0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00276A08 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A7228; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A7228 */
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

extern unsigned int D_001ABD28[];
extern int D_001ABEC0[];
extern int D_001ABEC8[];
extern int D_001ABED0[];
extern char D_00276A08[][256];
extern Panel D_00276C08[];
extern Rect D_00276CB0[];

extern unsigned int func_096F78(const char *text);
extern int func_0A7218(unsigned int length);
extern int func_09BE08(unsigned int id, Rect *out, float f);
extern int func_095D20(Rect *r);
extern int func_095D50(Rect *r);
extern int func_095D80(Rect *r);
extern int func_095E38(Rect *r);
extern void func_098AE0(Panel *p, short x, short y, short width, short height, int color);
extern void func_098BF0(Panel *p, int y);

void func_0A7228(int index)
{
    unsigned int half;

    D_001ABD28[index] = func_096F78(D_00276A08[index]);
    switch (func_0A7218(D_001ABD28[index] + 8)) {
    case 1:
        D_001ABEC0[index] = 0x4A6;
        D_001ABEC8[index] = 0x4A8;
        D_001ABED0[index] = 0x7A;
        D_001ABD28[index] = 248;
        break;
    case 0:
    default:
        D_001ABEC0[index] = 0x4A5;
        D_001ABEC8[index] = 0x4A7;
        D_001ABED0[index] = 0x79;
        break;
    }
    func_09BE08(D_001ABED0[index], &D_00276CB0[index], 0.0f);
    func_098AE0(&D_00276C08[index], func_095D20(&D_00276CB0[index]), func_095D50(&D_00276CB0[index]), func_095D80(&D_00276CB0[index]), func_095E38(&D_00276CB0[index]), 0x60402020);
    D_00276C08[index].rightMargin = D_00276C08[index].leftMargin = 4;
    D_00276C08[index].text = D_00276A08[index];
    D_00276C08[index].flags |= 3;
    half = (D_001ABD28[index] + 1) / 2;
    D_00276C08[index].left = 240 - D_00276C08[index].leftMargin;
    D_00276C08[index].left -= half;
    D_00276C08[index].right = 240 + D_00276C08[index].rightMargin;
    D_00276C08[index].right = half + D_00276C08[index].right;
    if (D_001ABD28[index] & 1)
        D_00276C08[index].right++;
    func_098BF0(&D_00276C08[index], -D_00276CB0[index].bottom);
}
