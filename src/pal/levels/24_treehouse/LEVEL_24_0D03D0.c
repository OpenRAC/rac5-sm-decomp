/* RAC5 role
 * Symbol: func_0D03D0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0D11D0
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
extern unsigned int func_0A30F0(char *text);
extern const char D_PAL_L24_001E6C10[];
extern int D_001D72F4;
extern int D_001D72D4;
extern int D_001D72E0;
extern unsigned int D_001D72D8;
extern int D_001D7300;
extern Row D_001D7308[];
extern unsigned short D_001D72CC;
extern unsigned short D_001D72D0;
extern char *D_001D72E8;
extern char *D_001D72EC;
extern char D_002F8F80[];
extern char D_002F8FB8[];

extern void func_09FAF8(void *p);
extern void func_0A26F8(int mode, float *offsets);
extern void func_0C38E0(int a);
extern void func_0A81B0(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A2518(unsigned int a);
extern void func_0A4D78(void *p);
extern int func_0A7F80(int a, unsigned short *r, float f);
extern int func_0A1EF8(unsigned short *r);
extern void func_0A42C0(short x, short y, char *text, float sx, float sy);
extern void func_0A33D0(short x, short y, char *text, float sx, float sy);
extern void func_0A4970(short x, short y, char *text, float sx, float sy);

void func_0D03D0(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001D72F4 != 0) return;
    func_09FAF8(D_002F8F80);
    func_0A26F8(2, 0);
    if (D_001D72D4 == 0) return;
    func_0C38E0(0x10);
    func_0A81B0(D_001D7308[D_001D7300].panel, 0xEF, 0x87, D_001D7308[D_001D7300].caption, 0xFFFFFFFF, 0.0f);
    func_0A2518(0xFFFFFFFF);
    func_0A4D78(D_002F8FB8);
    if (D_001D72E0 != 0) return;
    switch (D_001D72D8) {
    case 2:
        func_0A7F80(D_001D7308[D_001D7300].singleSlot, left.half, 0.0f);
        func_0A42C0(func_0A1EF8(left.half), left.half[6] + D_001D72D0, D_001D72EC, 0.9f, 0.9f);
        break;
    case 1:
        func_0A7F80(D_001D7308[D_001D7300].singleSlot, left.half, 0.0f);
        func_0A42C0(func_0A1EF8(left.half), left.half[6] + D_001D72D0, D_001D72E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0A7F80(D_001D7308[D_001D7300].leftSlot, left.half, 0.0f);
        func_0A7F80(D_001D7308[D_001D7300].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L24_001E6C10, D_001D72E8, D_001D72EC);
        if (available < func_0A30F0(text))
            scale = 0.7f;
        func_0A33D0(left.half[0] + D_001D72CC, left.half[6] + D_001D72D0, D_001D72E8, scale, scale);
        func_0A7F80(D_001D7308[D_001D7300].rightSlot, left.half, 0.0f);
        func_0A4970(right.half[4] + D_001D72CC, right.half[6] + D_001D72D0, D_001D72EC, scale, scale);
        break;
    }
}
