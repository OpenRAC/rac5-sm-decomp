/* RAC5 role
 * Symbol: func_0B77A8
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
 * Evidence: func_0A7E38 measures a text, func_0B7798 tests the length
 *   against 248, func_0ACCC8 reads a layout rectangle and func_0A99A0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00314608 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B77A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B77A8 */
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

extern unsigned int D_001EBBA8[];
extern int D_001EBD40[];
extern int D_001EBD48[];
extern int D_001EBD50[];
extern char D_00314608[][256];
extern Panel D_00314808[];
extern Rect D_003148B0[];

extern unsigned int func_0A7E38(const char *text);
extern int func_0B7798(unsigned int length);
extern int func_0ACCC8(unsigned int id, Rect *out, float f);
extern int func_0A6C40(Rect *r);
extern int func_0A6C70(Rect *r);
extern int func_0A6CA0(Rect *r);
extern int func_0A6D58(Rect *r);
extern void func_0A99A0(Panel *p, short x, short y, short width, short height, int color);
extern void func_0A9AB0(Panel *p, int y);

void func_0B77A8(int index)
{
    unsigned int half;

    D_001EBBA8[index] = func_0A7E38(D_00314608[index]);
    switch (func_0B7798(D_001EBBA8[index] + 8)) {
    case 1:
        D_001EBD40[index] = 0x4A6;
        D_001EBD48[index] = 0x4A8;
        D_001EBD50[index] = 0x7A;
        D_001EBBA8[index] = 248;
        break;
    case 0:
    default:
        D_001EBD40[index] = 0x4A5;
        D_001EBD48[index] = 0x4A7;
        D_001EBD50[index] = 0x79;
        break;
    }
    func_0ACCC8(D_001EBD50[index], &D_003148B0[index], 0.0f);
    func_0A99A0(&D_00314808[index], func_0A6C40(&D_003148B0[index]), func_0A6C70(&D_003148B0[index]), func_0A6CA0(&D_003148B0[index]), func_0A6D58(&D_003148B0[index]), 0x60402020);
    D_00314808[index].rightMargin = D_00314808[index].leftMargin = 4;
    D_00314808[index].text = D_00314608[index];
    D_00314808[index].flags |= 3;
    half = (D_001EBBA8[index] + 1) / 2;
    D_00314808[index].left = 240 - D_00314808[index].leftMargin;
    D_00314808[index].left -= half;
    D_00314808[index].right = 240 + D_00314808[index].rightMargin;
    D_00314808[index].right = half + D_00314808[index].right;
    if (D_001EBBA8[index] & 1)
        D_00314808[index].right++;
    func_0A9AB0(&D_00314808[index], -D_003148B0[index].bottom);
}
