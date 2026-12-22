/* RAC5 role
 * Symbol: func_099848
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
 * Evidence: func_08A140 measures a text, func_099838 tests the length
 *   against 248, func_08EFD0 reads a layout rectangle and func_08BCA8
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_0023FF88 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x099848; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x099848 */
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

extern unsigned int D_001514A8[];
extern int D_00151640[];
extern int D_00151648[];
extern int D_00151650[];
extern char D_0023FF88[][256];
extern Panel D_00240188[];
extern Rect D_00240230[];

extern unsigned int func_08A140(const char *text);
extern int func_099838(unsigned int length);
extern int func_08EFD0(unsigned int id, Rect *out, float f);
extern int func_088F48(Rect *r);
extern int func_088F78(Rect *r);
extern int func_088FA8(Rect *r);
extern int func_089060(Rect *r);
extern void func_08BCA8(Panel *p, short x, short y, short width, short height, int color);
extern void func_08BDB8(Panel *p, int y);

void func_099848(int index)
{
    unsigned int half;

    D_001514A8[index] = func_08A140(D_0023FF88[index]);
    switch (func_099838(D_001514A8[index] + 8)) {
    case 1:
        D_00151640[index] = 0x4A6;
        D_00151648[index] = 0x4A8;
        D_00151650[index] = 0x7A;
        D_001514A8[index] = 248;
        break;
    case 0:
    default:
        D_00151640[index] = 0x4A5;
        D_00151648[index] = 0x4A7;
        D_00151650[index] = 0x79;
        break;
    }
    func_08EFD0(D_00151650[index], &D_00240230[index], 0.0f);
    func_08BCA8(&D_00240188[index], func_088F48(&D_00240230[index]), func_088F78(&D_00240230[index]), func_088FA8(&D_00240230[index]), func_089060(&D_00240230[index]), 0x60402020);
    D_00240188[index].rightMargin = D_00240188[index].leftMargin = 4;
    D_00240188[index].text = D_0023FF88[index];
    D_00240188[index].flags |= 3;
    half = (D_001514A8[index] + 1) / 2;
    D_00240188[index].left = 240 - D_00240188[index].leftMargin;
    D_00240188[index].left -= half;
    D_00240188[index].right = 240 + D_00240188[index].rightMargin;
    D_00240188[index].right = half + D_00240188[index].right;
    if (D_001514A8[index] & 1)
        D_00240188[index].right++;
    func_08BDB8(&D_00240188[index], -D_00240230[index].bottom);
}
