/* RAC5 role
 * Symbol: func_0BFB10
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
 * Evidence: func_0B0188 measures a text, func_0BFB00 tests the length
 *   against 248, func_0B5018 reads a layout rectangle and func_0B1CF0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_0033FC48 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BFB10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BFB10 */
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

extern unsigned int D_002117E8[];
extern int D_00211980[];
extern int D_00211988[];
extern int D_00211990[];
extern char D_0033FC48[][256];
extern Panel D_0033FE48[];
extern Rect D_0033FEF0[];

extern unsigned int func_0B0188(const char *text);
extern int func_0BFB00(unsigned int length);
extern int func_0B5018(unsigned int id, Rect *out, float f);
extern int func_0AEF90(Rect *r);
extern int func_0AEFC0(Rect *r);
extern int func_0AEFF0(Rect *r);
extern int func_0AF0A8(Rect *r);
extern void func_0B1CF0(Panel *p, short x, short y, short width, short height, int color);
extern void func_0B1E00(Panel *p, int y);

void func_0BFB10(int index)
{
    unsigned int half;

    D_002117E8[index] = func_0B0188(D_0033FC48[index]);
    switch (func_0BFB00(D_002117E8[index] + 8)) {
    case 1:
        D_00211980[index] = 0x4A6;
        D_00211988[index] = 0x4A8;
        D_00211990[index] = 0x7A;
        D_002117E8[index] = 248;
        break;
    case 0:
    default:
        D_00211980[index] = 0x4A5;
        D_00211988[index] = 0x4A7;
        D_00211990[index] = 0x79;
        break;
    }
    func_0B5018(D_00211990[index], &D_0033FEF0[index], 0.0f);
    func_0B1CF0(&D_0033FE48[index], func_0AEF90(&D_0033FEF0[index]), func_0AEFC0(&D_0033FEF0[index]), func_0AEFF0(&D_0033FEF0[index]), func_0AF0A8(&D_0033FEF0[index]), 0x60402020);
    D_0033FE48[index].rightMargin = D_0033FE48[index].leftMargin = 4;
    D_0033FE48[index].text = D_0033FC48[index];
    D_0033FE48[index].flags |= 3;
    half = (D_002117E8[index] + 1) / 2;
    D_0033FE48[index].left = 240 - D_0033FE48[index].leftMargin;
    D_0033FE48[index].left -= half;
    D_0033FE48[index].right = 240 + D_0033FE48[index].rightMargin;
    D_0033FE48[index].right = half + D_0033FE48[index].right;
    if (D_002117E8[index] & 1)
        D_0033FE48[index].right++;
    func_0B1E00(&D_0033FE48[index], -D_0033FEF0[index].bottom);
}
