/* RAC5 role
 * Symbol: func_0C40F0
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
 * Evidence: func_0B41B0 measures a text, func_0C40E0 tests the length
 *   against 248, func_0B9040 reads a layout rectangle and func_0B5D18
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_003779C8 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C40F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C40F0 */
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

extern unsigned int D_002456E8[];
extern int D_00245880[];
extern int D_00245888[];
extern int D_00245890[];
extern char D_003779C8[][256];
extern Panel D_00377BC8[];
extern Rect D_00377C70[];

extern unsigned int func_0B41B0(const char *text);
extern int func_0C40E0(unsigned int length);
extern int func_0B9040(unsigned int id, Rect *out, float f);
extern int func_0B2F78(Rect *r);
extern int func_0B2FA8(Rect *r);
extern int func_0B2FD8(Rect *r);
extern int func_0B3090(Rect *r);
extern void func_0B5D18(Panel *p, short x, short y, short width, short height, int color);
extern void func_0B5E28(Panel *p, int y);

void func_0C40F0(int index)
{
    unsigned int half;

    D_002456E8[index] = func_0B41B0(D_003779C8[index]);
    switch (func_0C40E0(D_002456E8[index] + 8)) {
    case 1:
        D_00245880[index] = 0x4A6;
        D_00245888[index] = 0x4A8;
        D_00245890[index] = 0x7A;
        D_002456E8[index] = 248;
        break;
    case 0:
    default:
        D_00245880[index] = 0x4A5;
        D_00245888[index] = 0x4A7;
        D_00245890[index] = 0x79;
        break;
    }
    func_0B9040(D_00245890[index], &D_00377C70[index], 0.0f);
    func_0B5D18(&D_00377BC8[index], func_0B2F78(&D_00377C70[index]), func_0B2FA8(&D_00377C70[index]), func_0B2FD8(&D_00377C70[index]), func_0B3090(&D_00377C70[index]), 0x60402020);
    D_00377BC8[index].rightMargin = D_00377BC8[index].leftMargin = 4;
    D_00377BC8[index].text = D_003779C8[index];
    D_00377BC8[index].flags |= 3;
    half = (D_002456E8[index] + 1) / 2;
    D_00377BC8[index].left = 240 - D_00377BC8[index].leftMargin;
    D_00377BC8[index].left -= half;
    D_00377BC8[index].right = 240 + D_00377BC8[index].rightMargin;
    D_00377BC8[index].right = half + D_00377BC8[index].right;
    if (D_002456E8[index] & 1)
        D_00377BC8[index].right++;
    func_0B5E28(&D_00377BC8[index], -D_00377C70[index].bottom);
}
