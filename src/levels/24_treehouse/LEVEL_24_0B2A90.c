/* RAC5 role
 * Symbol: func_0B2A90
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
 * Evidence: func_0A30F0 measures a text, func_0B2A80 tests the length
 *   against 248, func_0A7F80 reads a layout rectangle and func_0A4C58
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_002F4608 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B2A90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B2A90 */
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

extern unsigned int D_001CD4A8[];
extern int D_001CD640[];
extern int D_001CD648[];
extern int D_001CD650[];
extern char D_002F4608[][256];
extern Panel D_002F4808[];
extern Rect D_002F48B0[];

extern unsigned int func_0A30F0(const char *text);
extern int func_0B2A80(unsigned int length);
extern int func_0A7F80(unsigned int id, Rect *out, float f);
extern int func_0A1EF8(Rect *r);
extern int func_0A1F28(Rect *r);
extern int func_0A1F58(Rect *r);
extern int func_0A2010(Rect *r);
extern void func_0A4C58(Panel *p, short x, short y, short width, short height, int color);
extern void func_0A4D68(Panel *p, int y);

void func_0B2A90(int index)
{
    unsigned int half;

    D_001CD4A8[index] = func_0A30F0(D_002F4608[index]);
    switch (func_0B2A80(D_001CD4A8[index] + 8)) {
    case 1:
        D_001CD640[index] = 0x4A6;
        D_001CD648[index] = 0x4A8;
        D_001CD650[index] = 0x7A;
        D_001CD4A8[index] = 248;
        break;
    case 0:
    default:
        D_001CD640[index] = 0x4A5;
        D_001CD648[index] = 0x4A7;
        D_001CD650[index] = 0x79;
        break;
    }
    func_0A7F80(D_001CD650[index], &D_002F48B0[index], 0.0f);
    func_0A4C58(&D_002F4808[index], func_0A1EF8(&D_002F48B0[index]), func_0A1F28(&D_002F48B0[index]), func_0A1F58(&D_002F48B0[index]), func_0A2010(&D_002F48B0[index]), 0x60402020);
    D_002F4808[index].rightMargin = D_002F4808[index].leftMargin = 4;
    D_002F4808[index].text = D_002F4608[index];
    D_002F4808[index].flags |= 3;
    half = (D_001CD4A8[index] + 1) / 2;
    D_002F4808[index].left = 240 - D_002F4808[index].leftMargin;
    D_002F4808[index].left -= half;
    D_002F4808[index].right = 240 + D_002F4808[index].rightMargin;
    D_002F4808[index].right = half + D_002F4808[index].right;
    if (D_001CD4A8[index] & 1)
        D_002F4808[index].right++;
    func_0A4D68(&D_002F4808[index], -D_002F48B0[index].bottom);
}
