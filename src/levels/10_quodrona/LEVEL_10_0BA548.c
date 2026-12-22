/* RAC5 role
 * Symbol: func_0BA548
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
 * Evidence: func_0AA990 measures a text, func_0BA538 tests the length
 *   against 248, func_0AF820 reads a layout rectangle and func_0AC4F8
 *   initializes a panel. The accepted caller at 0x0B8F90 copies the text into
 *   D_00331B48 first. The use of the four parallel slot tables outside this
 *   body is not checked.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BA548; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BA548 */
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

extern unsigned int D_00205828[];
extern int D_002059C0[];
extern int D_002059C8[];
extern int D_002059D0[];
extern char D_00331B48[][256];
extern Panel D_00331D48[];
extern Rect D_00331DF0[];

extern unsigned int func_0AA990(const char *text);
extern int func_0BA538(unsigned int length);
extern int func_0AF820(unsigned int id, Rect *out, float f);
extern int func_0A9798(Rect *r);
extern int func_0A97C8(Rect *r);
extern int func_0A97F8(Rect *r);
extern int func_0A98B0(Rect *r);
extern void func_0AC4F8(Panel *p, short x, short y, short width, short height, int color);
extern void func_0AC608(Panel *p, int y);

void func_0BA548(int index)
{
    unsigned int half;

    D_00205828[index] = func_0AA990(D_00331B48[index]);
    switch (func_0BA538(D_00205828[index] + 8)) {
    case 1:
        D_002059C0[index] = 0x4A6;
        D_002059C8[index] = 0x4A8;
        D_002059D0[index] = 0x7A;
        D_00205828[index] = 248;
        break;
    case 0:
    default:
        D_002059C0[index] = 0x4A5;
        D_002059C8[index] = 0x4A7;
        D_002059D0[index] = 0x79;
        break;
    }
    func_0AF820(D_002059D0[index], &D_00331DF0[index], 0.0f);
    func_0AC4F8(&D_00331D48[index], func_0A9798(&D_00331DF0[index]), func_0A97C8(&D_00331DF0[index]), func_0A97F8(&D_00331DF0[index]), func_0A98B0(&D_00331DF0[index]), 0x60402020);
    D_00331D48[index].rightMargin = D_00331D48[index].leftMargin = 4;
    D_00331D48[index].text = D_00331B48[index];
    D_00331D48[index].flags |= 3;
    half = (D_00205828[index] + 1) / 2;
    D_00331D48[index].left = 240 - D_00331D48[index].leftMargin;
    D_00331D48[index].left -= half;
    D_00331D48[index].right = 240 + D_00331D48[index].rightMargin;
    D_00331D48[index].right = half + D_00331D48[index].right;
    if (D_00205828[index] & 1)
        D_00331D48[index].right++;
    func_0AC608(&D_00331D48[index], -D_00331DF0[index].bottom);
}
