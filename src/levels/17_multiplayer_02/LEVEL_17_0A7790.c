/* RAC5 role
 * Symbol: func_0A7790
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
 * Evidence: func_097460 measures a text, func_0A7780 tests the length
 *   against 248, func_09C2F0 reads a layout rectangle and func_098FC8
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00267988 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A7790; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A7790 */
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

extern unsigned int D_0019DEA8[];
extern int D_0019E040[];
extern int D_0019E048[];
extern int D_0019E050[];
extern char D_00267988[][256];
extern Panel D_00267B88[];
extern Rect D_00267C30[];

extern unsigned int func_097460(const char *text);
extern int func_0A7780(unsigned int length);
extern int func_09C2F0(unsigned int id, Rect *out, float f);
extern int func_096208(Rect *r);
extern int func_096238(Rect *r);
extern int func_096268(Rect *r);
extern int func_096320(Rect *r);
extern void func_098FC8(Panel *p, short x, short y, short width, short height, int color);
extern void func_0990D8(Panel *p, int y);

void func_0A7790(int index)
{
    unsigned int half;

    D_0019DEA8[index] = func_097460(D_00267988[index]);
    switch (func_0A7780(D_0019DEA8[index] + 8)) {
    case 1:
        D_0019E040[index] = 0x4A6;
        D_0019E048[index] = 0x4A8;
        D_0019E050[index] = 0x7A;
        D_0019DEA8[index] = 248;
        break;
    case 0:
    default:
        D_0019E040[index] = 0x4A5;
        D_0019E048[index] = 0x4A7;
        D_0019E050[index] = 0x79;
        break;
    }
    func_09C2F0(D_0019E050[index], &D_00267C30[index], 0.0f);
    func_098FC8(&D_00267B88[index], func_096208(&D_00267C30[index]), func_096238(&D_00267C30[index]), func_096268(&D_00267C30[index]), func_096320(&D_00267C30[index]), 0x60402020);
    D_00267B88[index].rightMargin = D_00267B88[index].leftMargin = 4;
    D_00267B88[index].text = D_00267988[index];
    D_00267B88[index].flags |= 3;
    half = (D_0019DEA8[index] + 1) / 2;
    D_00267B88[index].left = 240 - D_00267B88[index].leftMargin;
    D_00267B88[index].left -= half;
    D_00267B88[index].right = 240 + D_00267B88[index].rightMargin;
    D_00267B88[index].right = half + D_00267B88[index].right;
    if (D_0019DEA8[index] & 1)
        D_00267B88[index].right++;
    func_0990D8(&D_00267B88[index], -D_00267C30[index].bottom);
}
