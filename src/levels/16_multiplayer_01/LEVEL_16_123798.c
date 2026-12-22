/* RAC5 role
 * Symbol: func_123798
 * Name: DrawMatchOptionsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu pages
 * Confidence: medium
 * Behavior: Draws one multiplayer menu page: a full-screen gradient, the
 *   title with its button icons, a list, two hint texts, and two lines that
 *   join a label with the name of the selected mode (values 16 to 19) and of
 *   the selected variant (values 0 to 2). Unknown values use the default
 *   string D_001D0248.
 * Evidence: All texts come from func_10F330, the string lookup, and are
 *   joined with sprintf; the last call draws sprite 0x50D over the page. The
 *   mode and the variant are read from offsets 0x180 and 0x184 of the record
 *   in D_001E00A8. The names of the modes are only known through their string
 *   keys.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x123798; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x123798 */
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

extern DisplaySelection *D_001E00A8;
extern int D_001B92C8[];
extern int D_001BC060, D_001BC064, D_001BC068, D_001BC06C;
extern int D_001BC050, D_001BC054, D_001BC058;
extern unsigned char D_002E1F38[];
extern const char D_001D0248[];
extern const char D_001D0250[];
extern MenuColors D_001AAAB0;

extern char *func_10F330(int key);
extern void func_11DC90(char *title, int *options, int enabled, int *alt);
extern void func_09AC30(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_09D198(int item, unsigned int color, float offset);
extern void func_0A94B0(void *table);
extern void func_097360(unsigned int color);
extern int func_09CDF8(int item, TextRect *rect, float offset);
extern void func_097FB0(short x, short y, const char *text);
extern unsigned int func_0A1420(MenuColors *colors);
extern void func_097350(unsigned int color);
extern void func_09DAF0(int item, int flags, int x, int y,
                        float scale_x, float scale_y, unsigned int color,
                        float offset_x, float offset_y);
extern int sprintf(char *dst, const char *format, ...);

void func_123798(void)
{
    TextRect rect;
    char text[256];
    const char *value;
    const char *second;

    func_09AC30(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11DC90(func_10F330(0x719), D_001B92C8, 1, 0);
    func_09D198(0x22, 0xFFFFFFFF, 0.0f);
    func_0A94B0(D_002E1F38);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x11B, &rect, 0.0f);
    func_097FB0((short)rect.left, (short)rect.bottom, func_10F330(0x70C));
    func_09CDF8(0x113, &rect, 0.0f);
    func_097FB0((short)rect.left, (short)rect.bottom, func_10F330(0x6F7));

    value = D_001D0248;
    switch (D_001E00A8->mode) {
    case 16:
        value = func_10F330(D_001BC060);
        break;
    case 17:
        value = func_10F330(D_001BC064);
        break;
    case 18:
        value = func_10F330(D_001BC068);
        break;
    case 19:
        value = func_10F330(D_001BC06C);
        break;
    }
    func_09CDF8(0x116, &rect, 0.0f);
    sprintf(text, D_001D0250, func_10F330(0x70E), value);
    func_097FB0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    second = D_001D0248;
    switch (D_001E00A8->variant) {
    case 0:
        second = func_10F330(D_001BC050);
        break;
    case 1:
        second = func_10F330(D_001BC054);
        break;
    case 2:
        second = func_10F330(D_001BC058);
        break;
    }
    func_09CDF8(0x118, &rect, 0.0f);
    sprintf(text, D_001D0250, func_10F330(0x70D), second);
    func_097FB0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_097350(func_0A1420(&D_001AAAB0));
    func_09DAF0(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
