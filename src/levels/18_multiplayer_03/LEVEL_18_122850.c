/* RAC5 role
 * Symbol: func_122850
 * Name: DrawMatchOptionsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu pages
 * Confidence: medium
 * Behavior: Draws one multiplayer menu page: a full-screen gradient, the
 *   title with its button icons, a list, two hint texts, and two lines that
 *   join a label with the name of the selected mode (values 16 to 19) and of
 *   the selected variant (values 0 to 2). Unknown values use the default
 *   string D_001D17C8.
 * Evidence: All texts come from func_10DFE0, the string lookup, and are
 *   joined with sprintf; the last call draws sprite 0x50D over the page. The
 *   mode and the variant are read from offsets 0x180 and 0x184 of the record
 *   in D_001E0428. The names of the modes are only known through their string
 *   keys.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x122850; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x122850 */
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

extern DisplaySelection *D_001E0428;
extern int D_001BA748[];
extern int D_001BD4E0, D_001BD4E4, D_001BD4E8, D_001BD4EC;
extern int D_001BD4D0, D_001BD4D4, D_001BD4D8;
extern unsigned char D_002E22B8[];
extern const char D_001D17C8[];
extern const char D_001D17D0[];
extern MenuColors D_001ABF30;

extern char *func_10DFE0(int key);
extern void func_11CD48(char *title, int *options, int enabled, int *alt);
extern void func_099C40(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_09C1A8(int item, unsigned int color, float offset);
extern void func_0A8488(void *table);
extern void func_096370(unsigned int color);
extern int func_09BE08(int item, TextRect *rect, float offset);
extern void func_096FC0(short x, short y, const char *text);
extern unsigned int func_0A0430(MenuColors *colors);
extern void func_096360(unsigned int color);
extern void func_09CB00(int item, int flags, int x, int y,
                        float scale_x, float scale_y, unsigned int color,
                        float offset_x, float offset_y);
extern int sprintf(char *dst, const char *format, ...);

void func_122850(void)
{
    TextRect rect;
    char text[256];
    const char *value;
    const char *second;

    func_099C40(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11CD48(func_10DFE0(0x719), D_001BA748, 1, 0);
    func_09C1A8(0x22, 0xFFFFFFFF, 0.0f);
    func_0A8488(D_002E22B8);
    func_096370(0xFFFFFFFF);
    func_09BE08(0x11B, &rect, 0.0f);
    func_096FC0((short)rect.left, (short)rect.bottom, func_10DFE0(0x70C));
    func_09BE08(0x113, &rect, 0.0f);
    func_096FC0((short)rect.left, (short)rect.bottom, func_10DFE0(0x6F7));

    value = D_001D17C8;
    switch (D_001E0428->mode) {
    case 16:
        value = func_10DFE0(D_001BD4E0);
        break;
    case 17:
        value = func_10DFE0(D_001BD4E4);
        break;
    case 18:
        value = func_10DFE0(D_001BD4E8);
        break;
    case 19:
        value = func_10DFE0(D_001BD4EC);
        break;
    }
    func_09BE08(0x116, &rect, 0.0f);
    sprintf(text, D_001D17D0, func_10DFE0(0x70E), value);
    func_096FC0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    second = D_001D17C8;
    switch (D_001E0428->variant) {
    case 0:
        second = func_10DFE0(D_001BD4D0);
        break;
    case 1:
        second = func_10DFE0(D_001BD4D4);
        break;
    case 2:
        second = func_10DFE0(D_001BD4D8);
        break;
    }
    func_09BE08(0x118, &rect, 0.0f);
    sprintf(text, D_001D17D0, func_10DFE0(0x70D), second);
    func_096FC0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_096360(func_0A0430(&D_001ABF30));
    func_09CB00(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
