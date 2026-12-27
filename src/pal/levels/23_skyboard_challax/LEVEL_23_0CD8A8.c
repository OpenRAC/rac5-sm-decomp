/* RAC5 role
 * Symbol: func_0CD8A8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0CE6A0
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
extern unsigned int func_0A05E8(char *text);
extern const char D_PAL_L23_001E8F10[];
extern int D_001D9A74;
extern int D_001D9A54;
extern int D_001D9A60;
extern unsigned int D_001D9A58;
extern int D_001D9A80;
extern Row D_001D9A88[];
extern unsigned short D_001D9A4C;
extern unsigned short D_001D9A50;
extern char *D_001D9A68;
extern char *D_001D9A6C;
extern char D_002FE500[];
extern char D_002FE538[];

extern void func_09CFF0(void *p);
extern void func_09FBF0(int mode, float *offsets);
extern void func_0C0E50(int a);
extern void func_0A56A8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_09FA10(unsigned int a);
extern void func_0A2270(void *p);
extern int func_0A5478(int a, unsigned short *r, float f);
extern int func_09F3F0(unsigned short *r);
extern void func_0A17B8(short x, short y, char *text, float sx, float sy);
extern void func_0A08C8(short x, short y, char *text, float sx, float sy);
extern void func_0A1E68(short x, short y, char *text, float sx, float sy);

void func_0CD8A8(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001D9A74 != 0) return;
    func_09CFF0(D_002FE500);
    func_09FBF0(2, 0);
    if (D_001D9A54 == 0) return;
    func_0C0E50(0x10);
    func_0A56A8(D_001D9A88[D_001D9A80].panel, 0xEF, 0x87, D_001D9A88[D_001D9A80].caption, 0xFFFFFFFF, 0.0f);
    func_09FA10(0xFFFFFFFF);
    func_0A2270(D_002FE538);
    if (D_001D9A60 != 0) return;
    switch (D_001D9A58) {
    case 2:
        func_0A5478(D_001D9A88[D_001D9A80].singleSlot, left.half, 0.0f);
        func_0A17B8(func_09F3F0(left.half), left.half[6] + D_001D9A50, D_001D9A6C, 0.9f, 0.9f);
        break;
    case 1:
        func_0A5478(D_001D9A88[D_001D9A80].singleSlot, left.half, 0.0f);
        func_0A17B8(func_09F3F0(left.half), left.half[6] + D_001D9A50, D_001D9A68, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0A5478(D_001D9A88[D_001D9A80].leftSlot, left.half, 0.0f);
        func_0A5478(D_001D9A88[D_001D9A80].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L23_001E8F10, D_001D9A68, D_001D9A6C);
        if (available < func_0A05E8(text))
            scale = 0.7f;
        func_0A08C8(left.half[0] + D_001D9A4C, left.half[6] + D_001D9A50, D_001D9A68, scale, scale);
        func_0A5478(D_001D9A88[D_001D9A80].rightSlot, left.half, 0.0f);
        func_0A1E68(right.half[4] + D_001D9A4C, right.half[6] + D_001D9A50, D_001D9A6C, scale, scale);
        break;
    }
}
