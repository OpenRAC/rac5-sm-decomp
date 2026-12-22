/* RAC5 role
 * Symbol: func_0A7B28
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
 * Evidence: func_0977F8 measures a text, func_0A7B18 tests the length
 *   against 248, func_09C688 reads a layout rectangle and func_099360
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00276808 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A7B28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A7B28 */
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

extern unsigned int D_001ABA28[];
extern int D_001ABBC0[];
extern int D_001ABBC8[];
extern int D_001ABBD0[];
extern char D_00276808[][256];
extern Panel D_00276A08[];
extern Rect D_00276AB0[];

extern unsigned int func_0977F8(const char *text);
extern int func_0A7B18(unsigned int length);
extern int func_09C688(unsigned int id, Rect *out, float f);
extern int func_0965A0(Rect *r);
extern int func_0965D0(Rect *r);
extern int func_096600(Rect *r);
extern int func_0966B8(Rect *r);
extern void func_099360(Panel *p, short x, short y, short width, short height, int color);
extern void func_099470(Panel *p, int y);

void func_0A7B28(int index)
{
    unsigned int half;

    D_001ABA28[index] = func_0977F8(D_00276808[index]);
    switch (func_0A7B18(D_001ABA28[index] + 8)) {
    case 1:
        D_001ABBC0[index] = 0x4A6;
        D_001ABBC8[index] = 0x4A8;
        D_001ABBD0[index] = 0x7A;
        D_001ABA28[index] = 248;
        break;
    case 0:
    default:
        D_001ABBC0[index] = 0x4A5;
        D_001ABBC8[index] = 0x4A7;
        D_001ABBD0[index] = 0x79;
        break;
    }
    func_09C688(D_001ABBD0[index], &D_00276AB0[index], 0.0f);
    func_099360(&D_00276A08[index], func_0965A0(&D_00276AB0[index]), func_0965D0(&D_00276AB0[index]), func_096600(&D_00276AB0[index]), func_0966B8(&D_00276AB0[index]), 0x60402020);
    D_00276A08[index].rightMargin = D_00276A08[index].leftMargin = 4;
    D_00276A08[index].text = D_00276808[index];
    D_00276A08[index].flags |= 3;
    half = (D_001ABA28[index] + 1) / 2;
    D_00276A08[index].left = 240 - D_00276A08[index].leftMargin;
    D_00276A08[index].left -= half;
    D_00276A08[index].right = 240 + D_00276A08[index].rightMargin;
    D_00276A08[index].right = half + D_00276A08[index].right;
    if (D_001ABA28[index] & 1)
        D_00276A08[index].right++;
    func_099470(&D_00276A08[index], -D_00276AB0[index].bottom);
}
