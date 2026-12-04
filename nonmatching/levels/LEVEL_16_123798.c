/* USA LEVEL_16.REL 0x123798, 840 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 808/840 bytes, 197 differing words, first at +0x2C.
 * Reopen after checking how the mode and variant switches carry the input key.
 */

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
extern const char D_001D0250[];
extern MenuColors D_001AAAB0;

extern char *func_10F330(int key);
extern void func_11DC90(char *title, int *options, int enabled, int *alt);
extern void func_09AC30(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int top_left, unsigned int top_right,
                        unsigned int bottom_left, unsigned int bottom_right);
extern void func_09D198(int item, unsigned int color, float offset);
extern void func_0A94B0(void *table);
extern void func_097360(unsigned int color);
extern void func_09CDF8(int item, TextRect *rect, float offset);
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
    DisplaySelection *selection;
    int key;
    char *value;

    func_09AC30(1.0f, 1.0f, 0.0f, 0, 0, 480, 272,
                0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    func_11DC90(func_10F330(0x719), D_001B92C8, 1, 0);
    func_09D198(0x22, 0xFFFFFFFF, 0.0f);
    func_0A94B0(D_002E1F38);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x11B, &rect, 0.0f);
    func_097FB0((short)rect.left, (short)rect.bottom, func_10F330(0x70C));
    func_09CDF8(0x113, &rect, 0.0f);
    func_097FB0((short)rect.left, (short)rect.bottom, func_10F330(0x6F7));

    selection = D_001E00A8;
    /* Outside the four listed modes the original passes the selection address. */
    key = (int)selection;
    switch (selection->mode) {
    case 16: key = D_001BC060; break;
    case 17: key = D_001BC064; break;
    case 18: key = D_001BC068; break;
    case 19: key = D_001BC06C; break;
    }
    value = func_10F330(key);
    func_09CDF8(0x116, &rect, 0.0f);
    sprintf(text, D_001D0250, func_10F330(0x70E), value);
    func_097FB0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);

    key = D_001E00A8->variant;
    switch (key) {
    case 0: key = D_001BC050; break;
    case 1: key = D_001BC054; break;
    case 2: key = D_001BC058; break;
    }
    value = func_10F330(key);
    func_09CDF8(0x118, &rect, 0.0f);
    sprintf(text, D_001D0250, func_10F330(0x70D), value);
    func_097FB0((short)rect.left, (short)((rect.top + rect.bottom) / 2), text);
    func_097350(func_0A1420(&D_001AAAB0));
    func_09DAF0(0x50D, 4, 0, 0, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}
