/* RAC5 role
 * Symbol: func_0AFF98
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
 * Evidence: func_0A05E8 measures a text, func_0AFF88 tests the length
 *   against 248, func_0A5478 reads a layout rectangle and func_0A2150
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_002F9B88 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AFF98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AFF98 */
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

extern unsigned int D_001CFC28[];
extern int D_001CFDC0[];
extern int D_001CFDC8[];
extern int D_001CFDD0[];
extern char D_002F9B88[][256];
extern Panel D_002F9D88[];
extern Rect D_002F9E30[];

extern unsigned int func_0A05E8(const char *text);
extern int func_0AFF88(unsigned int length);
extern int func_0A5478(unsigned int id, Rect *out, float f);
extern int func_09F3F0(Rect *r);
extern int func_09F420(Rect *r);
extern int func_09F450(Rect *r);
extern int func_09F508(Rect *r);
extern void func_0A2150(Panel *p, short x, short y, short width, short height, int color);
extern void func_0A2260(Panel *p, int y);

void func_0AFF98(int index)
{
    unsigned int half;

    D_001CFC28[index] = func_0A05E8(D_002F9B88[index]);
    switch (func_0AFF88(D_001CFC28[index] + 8)) {
    case 1:
        D_001CFDC0[index] = 0x4A6;
        D_001CFDC8[index] = 0x4A8;
        D_001CFDD0[index] = 0x7A;
        D_001CFC28[index] = 248;
        break;
    case 0:
    default:
        D_001CFDC0[index] = 0x4A5;
        D_001CFDC8[index] = 0x4A7;
        D_001CFDD0[index] = 0x79;
        break;
    }
    func_0A5478(D_001CFDD0[index], &D_002F9E30[index], 0.0f);
    func_0A2150(&D_002F9D88[index], func_09F3F0(&D_002F9E30[index]), func_09F420(&D_002F9E30[index]), func_09F450(&D_002F9E30[index]), func_09F508(&D_002F9E30[index]), 0x60402020);
    D_002F9D88[index].rightMargin = D_002F9D88[index].leftMargin = 4;
    D_002F9D88[index].text = D_002F9B88[index];
    D_002F9D88[index].flags |= 3;
    half = (D_001CFC28[index] + 1) / 2;
    D_002F9D88[index].left = 240 - D_002F9D88[index].leftMargin;
    D_002F9D88[index].left -= half;
    D_002F9D88[index].right = 240 + D_002F9D88[index].rightMargin;
    D_002F9D88[index].right = half + D_002F9D88[index].right;
    if (D_001CFC28[index] & 1)
        D_002F9D88[index].right++;
    func_0A2260(&D_002F9D88[index], -D_002F9E30[index].bottom);
}
