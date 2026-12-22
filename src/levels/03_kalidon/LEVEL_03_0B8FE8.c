/* RAC5 role
 * Symbol: func_0B8FE8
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
 * Evidence: func_0A95F8 measures a text, func_0B8FD8 tests the length
 *   against 248, func_0AE488 reads a layout rectangle and func_0AB160
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_003435C8 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B8FE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B8FE8 */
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

extern unsigned int D_00214EA8[];
extern int D_00215040[];
extern int D_00215048[];
extern int D_00215050[];
extern char D_003435C8[][256];
extern Panel D_003437C8[];
extern Rect D_00343870[];

extern unsigned int func_0A95F8(const char *text);
extern int func_0B8FD8(unsigned int length);
extern int func_0AE488(unsigned int id, Rect *out, float f);
extern int func_0A8400(Rect *r);
extern int func_0A8430(Rect *r);
extern int func_0A8460(Rect *r);
extern int func_0A8518(Rect *r);
extern void func_0AB160(Panel *p, short x, short y, short width, short height, int color);
extern void func_0AB270(Panel *p, int y);

void func_0B8FE8(int index)
{
    unsigned int half;

    D_00214EA8[index] = func_0A95F8(D_003435C8[index]);
    switch (func_0B8FD8(D_00214EA8[index] + 8)) {
    case 1:
        D_00215040[index] = 0x4A6;
        D_00215048[index] = 0x4A8;
        D_00215050[index] = 0x7A;
        D_00214EA8[index] = 248;
        break;
    case 0:
    default:
        D_00215040[index] = 0x4A5;
        D_00215048[index] = 0x4A7;
        D_00215050[index] = 0x79;
        break;
    }
    func_0AE488(D_00215050[index], &D_00343870[index], 0.0f);
    func_0AB160(&D_003437C8[index], func_0A8400(&D_00343870[index]), func_0A8430(&D_00343870[index]), func_0A8460(&D_00343870[index]), func_0A8518(&D_00343870[index]), 0x60402020);
    D_003437C8[index].rightMargin = D_003437C8[index].leftMargin = 4;
    D_003437C8[index].text = D_003435C8[index];
    D_003437C8[index].flags |= 3;
    half = (D_00214EA8[index] + 1) / 2;
    D_003437C8[index].left = 240 - D_003437C8[index].leftMargin;
    D_003437C8[index].left -= half;
    D_003437C8[index].right = 240 + D_003437C8[index].rightMargin;
    D_003437C8[index].right = half + D_003437C8[index].right;
    if (D_00214EA8[index] & 1)
        D_003437C8[index].right++;
    func_0AB270(&D_003437C8[index], -D_00343870[index].bottom);
}
