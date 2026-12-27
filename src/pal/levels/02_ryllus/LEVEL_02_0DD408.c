/* RAC5 role
 * Symbol: func_0DD408
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0DE270
 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int sprintf(char *, const char *, ...);
extern unsigned int func_0B0188(char *text);
extern const char D_PAL_L02_0022AE10[];
extern int D_0021B634;
extern int D_0021B614;
extern int D_0021B620;
extern unsigned int D_0021B618;
extern int D_0021B640;
extern Row D_0021B648[];
extern unsigned short D_0021B60C;
extern unsigned short D_0021B610;
extern char *D_0021B628;
extern char *D_0021B62C;
extern char D_003445C0[];
extern char D_003445F8[];

extern void func_0ACB90(void *p);
extern void func_0AF790(int mode, float *offsets);
extern void func_0D0928(int a);
extern void func_0B5248(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0AF5B0(unsigned int a);
extern void func_0B1E10(void *p);
extern int func_0B5018(int a, unsigned short *r, float f);
extern int func_0AEF90(unsigned short *r);
extern void func_0B1358(short x, short y, char *text, float sx, float sy);
extern void func_0B0468(short x, short y, char *text, float sx, float sy);
extern void func_0B1A08(short x, short y, char *text, float sx, float sy);

void func_0DD408(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0021B634 != 0) return;
    func_0ACB90(D_003445C0);
    func_0AF790(2, 0);
    if (D_0021B614 == 0) return;
    func_0D0928(0x10);
    func_0B5248(D_0021B648[D_0021B640].panel, 0xEF, 0x87, D_0021B648[D_0021B640].caption, 0xFFFFFFFF, 0.0f);
    func_0AF5B0(0xFFFFFFFF);
    func_0B1E10(D_003445F8);
    if (D_0021B620 != 0) return;
    switch (D_0021B618) {
    case 2:
        func_0B5018(D_0021B648[D_0021B640].singleSlot, left.half, 0.0f);
        func_0B1358(func_0AEF90(left.half), left.half[6] + D_0021B610, D_0021B62C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B5018(D_0021B648[D_0021B640].singleSlot, left.half, 0.0f);
        func_0B1358(func_0AEF90(left.half), left.half[6] + D_0021B610, D_0021B628, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0B5018(D_0021B648[D_0021B640].leftSlot, left.half, 0.0f);
        func_0B5018(D_0021B648[D_0021B640].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L02_0022AE10, D_0021B628, D_0021B62C);
        if (available < func_0B0188(text))
            scale = 0.7f;
        func_0B0468(left.half[0] + D_0021B60C, left.half[6] + D_0021B610, D_0021B628, scale, scale);
        func_0B5018(D_0021B648[D_0021B640].rightSlot, left.half, 0.0f);
        func_0B1A08(right.half[4] + D_0021B60C, right.half[6] + D_0021B610, D_0021B62C, scale, scale);
        break;
    }
}
