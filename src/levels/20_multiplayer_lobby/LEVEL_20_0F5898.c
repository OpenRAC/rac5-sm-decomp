/* RAC5 role
 * Symbol: func_0F5898
 * Name: DrawMatchOptionsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu pages
 * Confidence: medium
 * Behavior: Draws one multiplayer menu page: a full-screen gradient, the
 *   title with its button icons, a list, two hint texts, and two lines that
 *   join a label with the name of the selected mode (values 16 to 19) and of
 *   the selected variant (values 0 to 2). Unknown values use the default
 *   string D_001312B8.
 * Evidence: All texts come from func_0E2118, the string lookup, and are
 *   joined with sprintf; the last call draws sprite 0x50D over the page. The
 *   mode and the variant are read from offsets 0x180 and 0x184 of the record
 *   in D_00137A28. The names of the modes are only known through their string
 *   keys.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F5898; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F5898 */
typedef struct DisplaySelection {
    unsigned char prefix[0x180];
    int mode;
    int variant;
} DisplaySelection;

typedef struct TextRect {
    int left;
    int top;
    int right;
    int bottom;
} TextRect;

typedef struct MenuColors {
    unsigned int from;
    unsigned int to;
    float fraction;
} MenuColors;

extern DisplaySelection *D_00137A28;
extern int D_0011B968[];
extern int D_0011E700, D_0011E704, D_0011E708, D_0011E70C;
extern int D_0011E6F0, D_0011E6F4, D_0011E6F8;
extern unsigned char D_00205478[];
extern const char D_001312B8[];
extern const char D_001312C0[];
extern MenuColors D_0010D190;

extern char *func_0E2118(int key);
extern void func_0EFD90(char *title, int *options, int enabled, int *alt);
extern void func_085328(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_087890(int item, unsigned int color, float offset);
extern void func_0939E0(void *table);
extern void func_081A58(unsigned int color);
extern int func_0874F0(int item, TextRect *rect, float offset);
extern void func_0826A8(short x, short y, const char *text);
extern unsigned int func_08BB18(MenuColors *colors);
extern void func_081A48(unsigned int color);
extern void func_0881E8(int item, int flags, int x, int y,
                        float scale_x, float scale_y, unsigned int color,
                        float offset_x, float offset_y);
extern int sprintf(char *dst, const char *format, ...);

void func_0F5898(void)
{
    TextRect rect;
    char text[256];
    const char *value;
    const char *second;

    func_085328(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_0EFD90(func_0E2118(0x719), D_0011B968, 1, 0);
    func_087890(0x22, 0xFFFFFFFF, 0.0f);
    func_0939E0(D_00205478);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x11B, &rect, 0.0f);
    func_0826A8((short)rect.left, (short)rect.bottom, func_0E2118(0x70C));
    func_0874F0(0x113, &rect, 0.0f);
    func_0826A8((short)rect.left, (short)rect.bottom, func_0E2118(0x6F7));

    value = D_001312B8;
    switch (D_00137A28->mode) {
    case 16:
        value = func_0E2118(D_0011E700);
        break;
    case 17:
        value = func_0E2118(D_0011E704);
        break;
    case 18:
        value = func_0E2118(D_0011E708);
        break;
    case 19:
        value = func_0E2118(D_0011E70C);
        break;
    }
    func_0874F0(0x116, &rect, 0.0f);
    sprintf(text, D_001312C0, func_0E2118(0x70E), value);
    func_0826A8((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    second = D_001312B8;
    switch (D_00137A28->variant) {
    case 0:
        second = func_0E2118(D_0011E6F0);
        break;
    case 1:
        second = func_0E2118(D_0011E6F4);
        break;
    case 2:
        second = func_0E2118(D_0011E6F8);
        break;
    }
    func_0874F0(0x118, &rect, 0.0f);
    sprintf(text, D_001312C0, func_0E2118(0x70D), second);
    func_0826A8((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_081A48(func_08BB18(&D_0010D190));
    func_0881E8(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
