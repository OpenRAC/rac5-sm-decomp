/* RAC5 role
 * Symbol: func_0A8250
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
 * Evidence: func_097F68 measures a text, func_0A8240 tests the length
 *   against 248, func_09CDF8 reads a layout rectangle and func_099AD0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00276688 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A8250; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A8250 */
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

extern unsigned int D_001AA8A8[];
extern int D_001AAA40[];
extern int D_001AAA48[];
extern int D_001AAA50[];
extern char D_00276688[][256];
extern Panel D_00276888[];
extern Rect D_00276930[];

extern unsigned int func_097F68(const char *text);
extern int func_0A8240(unsigned int length);
extern int func_09CDF8(unsigned int id, Rect *out, float f);
extern int func_096D10(Rect *r);
extern int func_096D40(Rect *r);
extern int func_096D70(Rect *r);
extern int func_096E28(Rect *r);
extern void func_099AD0(Panel *p, short x, short y, short width, short height, int color);
extern void func_099BE0(Panel *p, int y);

void func_0A8250(int index)
{
    unsigned int half;

    D_001AA8A8[index] = func_097F68(D_00276688[index]);
    switch (func_0A8240(D_001AA8A8[index] + 8)) {
    case 1:
        D_001AAA40[index] = 0x4A6;
        D_001AAA48[index] = 0x4A8;
        D_001AAA50[index] = 0x7A;
        D_001AA8A8[index] = 248;
        break;
    case 0:
    default:
        D_001AAA40[index] = 0x4A5;
        D_001AAA48[index] = 0x4A7;
        D_001AAA50[index] = 0x79;
        break;
    }
    func_09CDF8(D_001AAA50[index], &D_00276930[index], 0.0f);
    func_099AD0(&D_00276888[index], func_096D10(&D_00276930[index]), func_096D40(&D_00276930[index]), func_096D70(&D_00276930[index]), func_096E28(&D_00276930[index]), 0x60402020);
    D_00276888[index].rightMargin = D_00276888[index].leftMargin = 4;
    D_00276888[index].text = D_00276688[index];
    D_00276888[index].flags |= 3;
    half = (D_001AA8A8[index] + 1) / 2;
    D_00276888[index].left = 240 - D_00276888[index].leftMargin;
    D_00276888[index].left -= half;
    D_00276888[index].right = 240 + D_00276888[index].rightMargin;
    D_00276888[index].right = half + D_00276888[index].right;
    if (D_001AA8A8[index] & 1)
        D_00276888[index].right++;
    func_099BE0(&D_00276888[index], -D_00276930[index].bottom);
}
