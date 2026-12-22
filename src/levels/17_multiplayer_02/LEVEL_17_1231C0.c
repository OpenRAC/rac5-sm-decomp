/* RAC5 role
 * Symbol: func_1231C0
 * Name: DrawMatchOptionsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu pages
 * Confidence: medium
 * Behavior: Draws one multiplayer menu page: a full-screen gradient, the
 *   title with its button icons, a list, two hint texts, and two lines that
 *   join a label with the name of the selected mode (values 16 to 19) and of
 *   the selected variant (values 0 to 2). Unknown values use the default
 *   string D_001C36C8.
 * Evidence: All texts come from func_10E8A8, the string lookup, and are
 *   joined with sprintf; the last call draws sprite 0x50D over the page. The
 *   mode and the variant are read from offsets 0x180 and 0x184 of the record
 *   in D_001D13A8. The names of the modes are only known through their string
 *   keys.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1231C0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1231C0 */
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

extern DisplaySelection *D_001D13A8;
extern int D_001AC8C0[];
extern int D_001AF658, D_001AF65C, D_001AF660, D_001AF664;
extern int D_001AF648, D_001AF64C, D_001AF650;
extern unsigned char D_002D3238[];
extern const char D_001C36C8[];
extern const char D_001C36D0[];
extern MenuColors D_0019E0B0;

extern char *func_10E8A8(int key);
extern void func_11D6B8(char *title, int *options, int enabled, int *alt);
extern void func_09A128(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_09C690(int item, unsigned int color, float offset);
extern void func_0A89F0(void *table);
extern void func_096858(unsigned int color);
extern int func_09C2F0(int item, TextRect *rect, float offset);
extern void func_0974A8(short x, short y, const char *text);
extern unsigned int func_0A0918(MenuColors *colors);
extern void func_096848(unsigned int color);
extern void func_09CFE8(int item, int flags, int x, int y,
                        float scale_x, float scale_y, unsigned int color,
                        float offset_x, float offset_y);
extern int sprintf(char *dst, const char *format, ...);

void func_1231C0(void)
{
    TextRect rect;
    char text[256];
    const char *value;
    const char *second;

    func_09A128(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11D6B8(func_10E8A8(0x719), D_001AC8C0, 1, 0);
    func_09C690(0x22, 0xFFFFFFFF, 0.0f);
    func_0A89F0(D_002D3238);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x11B, &rect, 0.0f);
    func_0974A8((short)rect.left, (short)rect.bottom, func_10E8A8(0x70C));
    func_09C2F0(0x113, &rect, 0.0f);
    func_0974A8((short)rect.left, (short)rect.bottom, func_10E8A8(0x6F7));

    value = D_001C36C8;
    switch (D_001D13A8->mode) {
    case 16:
        value = func_10E8A8(D_001AF658);
        break;
    case 17:
        value = func_10E8A8(D_001AF65C);
        break;
    case 18:
        value = func_10E8A8(D_001AF660);
        break;
    case 19:
        value = func_10E8A8(D_001AF664);
        break;
    }
    func_09C2F0(0x116, &rect, 0.0f);
    sprintf(text, D_001C36D0, func_10E8A8(0x70E), value);
    func_0974A8((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    second = D_001C36C8;
    switch (D_001D13A8->variant) {
    case 0:
        second = func_10E8A8(D_001AF648);
        break;
    case 1:
        second = func_10E8A8(D_001AF64C);
        break;
    case 2:
        second = func_10E8A8(D_001AF650);
        break;
    }
    func_09C2F0(0x118, &rect, 0.0f);
    sprintf(text, D_001C36D0, func_10E8A8(0x70D), second);
    func_0974A8((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_096848(func_0A0918(&D_0019E0B0));
    func_09CFE8(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
