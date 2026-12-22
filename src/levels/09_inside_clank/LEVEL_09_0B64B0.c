/* RAC5 role
 * Symbol: func_0B64B0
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
 * Evidence: func_0A6B28 measures a text, func_0B64A0 tests the length
 *   against 248, func_0AB9B8 reads a layout rectangle and func_0A8690
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_0030FEC8 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B64B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B64B0 */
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

extern unsigned int D_001E6628[];
extern int D_001E67C0[];
extern int D_001E67C8[];
extern int D_001E67D0[];
extern char D_0030FEC8[][256];
extern Panel D_003100C8[];
extern Rect D_00310170[];

extern unsigned int func_0A6B28(const char *text);
extern int func_0B64A0(unsigned int length);
extern int func_0AB9B8(unsigned int id, Rect *out, float f);
extern int func_0A5930(Rect *r);
extern int func_0A5960(Rect *r);
extern int func_0A5990(Rect *r);
extern int func_0A5A48(Rect *r);
extern void func_0A8690(Panel *p, short x, short y, short width, short height, int color);
extern void func_0A87A0(Panel *p, int y);

void func_0B64B0(int index)
{
    unsigned int half;

    D_001E6628[index] = func_0A6B28(D_0030FEC8[index]);
    switch (func_0B64A0(D_001E6628[index] + 8)) {
    case 1:
        D_001E67C0[index] = 0x4A6;
        D_001E67C8[index] = 0x4A8;
        D_001E67D0[index] = 0x7A;
        D_001E6628[index] = 248;
        break;
    case 0:
    default:
        D_001E67C0[index] = 0x4A5;
        D_001E67C8[index] = 0x4A7;
        D_001E67D0[index] = 0x79;
        break;
    }
    func_0AB9B8(D_001E67D0[index], &D_00310170[index], 0.0f);
    func_0A8690(&D_003100C8[index], func_0A5930(&D_00310170[index]), func_0A5960(&D_00310170[index]), func_0A5990(&D_00310170[index]), func_0A5A48(&D_00310170[index]), 0x60402020);
    D_003100C8[index].rightMargin = D_003100C8[index].leftMargin = 4;
    D_003100C8[index].text = D_0030FEC8[index];
    D_003100C8[index].flags |= 3;
    half = (D_001E6628[index] + 1) / 2;
    D_003100C8[index].left = 240 - D_003100C8[index].leftMargin;
    D_003100C8[index].left -= half;
    D_003100C8[index].right = 240 + D_003100C8[index].rightMargin;
    D_003100C8[index].right = half + D_003100C8[index].right;
    if (D_001E6628[index] & 1)
        D_003100C8[index].right++;
    func_0A87A0(&D_003100C8[index], -D_00310170[index].bottom);
}
