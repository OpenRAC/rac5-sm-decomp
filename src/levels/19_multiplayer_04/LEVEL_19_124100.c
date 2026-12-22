/* RAC5 role
 * Symbol: func_124100
 * Name: DrawMatchOptionsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu pages
 * Confidence: medium
 * Behavior: Draws one multiplayer menu page: a full-screen gradient, the
 *   title with its button icons, a list, two hint texts, and two lines that
 *   join a label with the name of the selected mode (values 16 to 19) and of
 *   the selected variant (values 0 to 2). Unknown values use the default
 *   string D_001D1448.
 * Evidence: All texts come from func_10F9D0, the string lookup, and are
 *   joined with sprintf; the last call draws sprite 0x50D over the page. The
 *   mode and the variant are read from offsets 0x180 and 0x184 of the record
 *   in D_001E0228. The names of the modes are only known through their string
 *   keys.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x124100; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x124100 */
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

extern DisplaySelection *D_001E0228;
extern int D_001BA440[];
extern int D_001BD1D8, D_001BD1DC, D_001BD1E0, D_001BD1E4;
extern int D_001BD1C8, D_001BD1CC, D_001BD1D0;
extern unsigned char D_002E20B8[];
extern const char D_001D1448[];
extern const char D_001D1450[];
extern MenuColors D_001ABC30;

extern char *func_10F9D0(int key);
extern void func_11E5F8(char *title, int *options, int enabled, int *alt);
extern void func_09A4C0(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_09CA28(int item, unsigned int color, float offset);
extern void func_0A8D88(void *table);
extern void func_096BF0(unsigned int color);
extern int func_09C688(int item, TextRect *rect, float offset);
extern void func_097840(short x, short y, const char *text);
extern unsigned int func_0A0CB0(MenuColors *colors);
extern void func_096BE0(unsigned int color);
extern void func_09D380(int item, int flags, int x, int y,
                        float scale_x, float scale_y, unsigned int color,
                        float offset_x, float offset_y);
extern int sprintf(char *dst, const char *format, ...);

void func_124100(void)
{
    TextRect rect;
    char text[256];
    const char *value;
    const char *second;

    func_09A4C0(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11E5F8(func_10F9D0(0x719), D_001BA440, 1, 0);
    func_09CA28(0x22, 0xFFFFFFFF, 0.0f);
    func_0A8D88(D_002E20B8);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x11B, &rect, 0.0f);
    func_097840((short)rect.left, (short)rect.bottom, func_10F9D0(0x70C));
    func_09C688(0x113, &rect, 0.0f);
    func_097840((short)rect.left, (short)rect.bottom, func_10F9D0(0x6F7));

    value = D_001D1448;
    switch (D_001E0228->mode) {
    case 16:
        value = func_10F9D0(D_001BD1D8);
        break;
    case 17:
        value = func_10F9D0(D_001BD1DC);
        break;
    case 18:
        value = func_10F9D0(D_001BD1E0);
        break;
    case 19:
        value = func_10F9D0(D_001BD1E4);
        break;
    }
    func_09C688(0x116, &rect, 0.0f);
    sprintf(text, D_001D1450, func_10F9D0(0x70E), value);
    func_097840((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    second = D_001D1448;
    switch (D_001E0228->variant) {
    case 0:
        second = func_10F9D0(D_001BD1C8);
        break;
    case 1:
        second = func_10F9D0(D_001BD1CC);
        break;
    case 2:
        second = func_10F9D0(D_001BD1D0);
        break;
    }
    func_09C688(0x118, &rect, 0.0f);
    sprintf(text, D_001D1450, func_10F9D0(0x70D), second);
    func_097840((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_096BE0(func_0A0CB0(&D_001ABC30));
    func_09D380(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
