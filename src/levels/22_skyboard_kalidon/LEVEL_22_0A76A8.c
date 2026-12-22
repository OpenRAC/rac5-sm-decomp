/* RAC5 role
 * Symbol: func_0A76A8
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
 * Evidence: func_097E88 measures a text, func_0A7698 tests the length
 *   against 248, func_09CD18 reads a layout rectangle and func_0999F0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_0027E308 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A76A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A76A8 */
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

extern unsigned int D_0015BBA8[];
extern int D_0015BD40[];
extern int D_0015BD48[];
extern int D_0015BD50[];
extern char D_0027E308[][256];
extern Panel D_0027E508[];
extern Rect D_0027E5B0[];

extern unsigned int func_097E88(const char *text);
extern int func_0A7698(unsigned int length);
extern int func_09CD18(unsigned int id, Rect *out, float f);
extern int func_096C90(Rect *r);
extern int func_096CC0(Rect *r);
extern int func_096CF0(Rect *r);
extern int func_096DA8(Rect *r);
extern void func_0999F0(Panel *p, short x, short y, short width, short height, int color);
extern void func_099B00(Panel *p, int y);

void func_0A76A8(int index)
{
    unsigned int half;

    D_0015BBA8[index] = func_097E88(D_0027E308[index]);
    switch (func_0A7698(D_0015BBA8[index] + 8)) {
    case 1:
        D_0015BD40[index] = 0x4A6;
        D_0015BD48[index] = 0x4A8;
        D_0015BD50[index] = 0x7A;
        D_0015BBA8[index] = 248;
        break;
    case 0:
    default:
        D_0015BD40[index] = 0x4A5;
        D_0015BD48[index] = 0x4A7;
        D_0015BD50[index] = 0x79;
        break;
    }
    func_09CD18(D_0015BD50[index], &D_0027E5B0[index], 0.0f);
    func_0999F0(&D_0027E508[index], func_096C90(&D_0027E5B0[index]), func_096CC0(&D_0027E5B0[index]), func_096CF0(&D_0027E5B0[index]), func_096DA8(&D_0027E5B0[index]), 0x60402020);
    D_0027E508[index].rightMargin = D_0027E508[index].leftMargin = 4;
    D_0027E508[index].text = D_0027E308[index];
    D_0027E508[index].flags |= 3;
    half = (D_0015BBA8[index] + 1) / 2;
    D_0027E508[index].left = 240 - D_0027E508[index].leftMargin;
    D_0027E508[index].left -= half;
    D_0027E508[index].right = 240 + D_0027E508[index].rightMargin;
    D_0027E508[index].right = half + D_0027E508[index].right;
    if (D_0015BBA8[index] & 1)
        D_0027E508[index].right++;
    func_099B00(&D_0027E508[index], -D_0027E5B0[index].bottom);
}
