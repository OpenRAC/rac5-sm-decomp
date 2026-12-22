/* RAC5 role
 * Symbol: func_092780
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
 * Evidence: func_082660 measures a text, func_092770 tests the length
 *   against 248, func_0874F0 reads a layout rectangle and func_0841C8
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00199EC8 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x092780; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x092780 */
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

extern unsigned int D_0010CF88[];
extern int D_0010D120[];
extern int D_0010D128[];
extern int D_0010D130[];
extern char D_00199EC8[][256];
extern Panel D_0019A0C8[];
extern Rect D_0019A170[];

extern unsigned int func_082660(const char *text);
extern int func_092770(unsigned int length);
extern int func_0874F0(unsigned int id, Rect *out, float f);
extern int func_081408(Rect *r);
extern int func_081438(Rect *r);
extern int func_081468(Rect *r);
extern int func_081520(Rect *r);
extern void func_0841C8(Panel *p, short x, short y, short width, short height, int color);
extern void func_0842D8(Panel *p, int y);

void func_092780(int index)
{
    unsigned int half;

    D_0010CF88[index] = func_082660(D_00199EC8[index]);
    switch (func_092770(D_0010CF88[index] + 8)) {
    case 1:
        D_0010D120[index] = 0x4A6;
        D_0010D128[index] = 0x4A8;
        D_0010D130[index] = 0x7A;
        D_0010CF88[index] = 248;
        break;
    case 0:
    default:
        D_0010D120[index] = 0x4A5;
        D_0010D128[index] = 0x4A7;
        D_0010D130[index] = 0x79;
        break;
    }
    func_0874F0(D_0010D130[index], &D_0019A170[index], 0.0f);
    func_0841C8(&D_0019A0C8[index], func_081408(&D_0019A170[index]), func_081438(&D_0019A170[index]), func_081468(&D_0019A170[index]), func_081520(&D_0019A170[index]), 0x60402020);
    D_0019A0C8[index].rightMargin = D_0019A0C8[index].leftMargin = 4;
    D_0019A0C8[index].text = D_00199EC8[index];
    D_0019A0C8[index].flags |= 3;
    half = (D_0010CF88[index] + 1) / 2;
    D_0019A0C8[index].left = 240 - D_0019A0C8[index].leftMargin;
    D_0019A0C8[index].left -= half;
    D_0019A0C8[index].right = 240 + D_0019A0C8[index].rightMargin;
    D_0019A0C8[index].right = half + D_0019A0C8[index].right;
    if (D_0010CF88[index] & 1)
        D_0019A0C8[index].right++;
    func_0842D8(&D_0019A0C8[index], -D_0019A170[index].bottom);
}
