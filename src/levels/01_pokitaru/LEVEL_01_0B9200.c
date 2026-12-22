/* RAC5 role
 * Symbol: func_0B9200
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
 * Evidence: func_0A9878 measures a text, func_0B91F0 tests the length
 *   against 248, func_0AE708 reads a layout rectangle and func_0AB3E0
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00328748 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B9200; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B9200 */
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

extern unsigned int D_001FC828[];
extern int D_001FC9C0[];
extern int D_001FC9C8[];
extern int D_001FC9D0[];
extern char D_00328748[][256];
extern Panel D_00328948[];
extern Rect D_003289F0[];

extern unsigned int func_0A9878(const char *text);
extern int func_0B91F0(unsigned int length);
extern int func_0AE708(unsigned int id, Rect *out, float f);
extern int func_0A8680(Rect *r);
extern int func_0A86B0(Rect *r);
extern int func_0A86E0(Rect *r);
extern int func_0A8798(Rect *r);
extern void func_0AB3E0(Panel *p, short x, short y, short width, short height, int color);
extern void func_0AB4F0(Panel *p, int y);

void func_0B9200(int index)
{
    unsigned int half;

    D_001FC828[index] = func_0A9878(D_00328748[index]);
    switch (func_0B91F0(D_001FC828[index] + 8)) {
    case 1:
        D_001FC9C0[index] = 0x4A6;
        D_001FC9C8[index] = 0x4A8;
        D_001FC9D0[index] = 0x7A;
        D_001FC828[index] = 248;
        break;
    case 0:
    default:
        D_001FC9C0[index] = 0x4A5;
        D_001FC9C8[index] = 0x4A7;
        D_001FC9D0[index] = 0x79;
        break;
    }
    func_0AE708(D_001FC9D0[index], &D_003289F0[index], 0.0f);
    func_0AB3E0(&D_00328948[index], func_0A8680(&D_003289F0[index]), func_0A86B0(&D_003289F0[index]), func_0A86E0(&D_003289F0[index]), func_0A8798(&D_003289F0[index]), 0x60402020);
    D_00328948[index].rightMargin = D_00328948[index].leftMargin = 4;
    D_00328948[index].text = D_00328748[index];
    D_00328948[index].flags |= 3;
    half = (D_001FC828[index] + 1) / 2;
    D_00328948[index].left = 240 - D_00328948[index].leftMargin;
    D_00328948[index].left -= half;
    D_00328948[index].right = 240 + D_00328948[index].rightMargin;
    D_00328948[index].right = half + D_00328948[index].right;
    if (D_001FC828[index] & 1)
        D_00328948[index].right++;
    func_0AB4F0(&D_00328948[index], -D_003289F0[index].bottom);
}
