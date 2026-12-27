/* RAC5 role
 * Symbol: func_0D5020
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0D5E78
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
extern unsigned int func_0A7E38(char *text);
extern const char D_PAL_L05_00204D90[];
extern int D_001F59F4;
extern int D_001F59D4;
extern int D_001F59E0;
extern unsigned int D_001F59D8;
extern int D_001F5A00;
extern Row D_001F5A08[];
extern unsigned short D_001F59CC;
extern unsigned short D_001F59D0;
extern char *D_001F59E8;
extern char *D_001F59EC;
extern char D_00318F80[];
extern char D_00318FB8[];

extern void func_0A4840(void *p);
extern void func_0A7440(int mode, float *offsets);
extern void func_0C85C0(int a);
extern void func_0ACEF8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A7260(unsigned int a);
extern void func_0A9AC0(void *p);
extern int func_0ACCC8(int a, unsigned short *r, float f);
extern int func_0A6C40(unsigned short *r);
extern void func_0A9008(short x, short y, char *text, float sx, float sy);
extern void func_0A8118(short x, short y, char *text, float sx, float sy);
extern void func_0A96B8(short x, short y, char *text, float sx, float sy);

void func_0D5020(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001F59F4 != 0) return;
    func_0A4840(D_00318F80);
    func_0A7440(2, 0);
    if (D_001F59D4 == 0) return;
    func_0C85C0(0x10);
    func_0ACEF8(D_001F5A08[D_001F5A00].panel, 0xEF, 0x87, D_001F5A08[D_001F5A00].caption, 0xFFFFFFFF, 0.0f);
    func_0A7260(0xFFFFFFFF);
    func_0A9AC0(D_00318FB8);
    if (D_001F59E0 != 0) return;
    switch (D_001F59D8) {
    case 2:
        func_0ACCC8(D_001F5A08[D_001F5A00].singleSlot, left.half, 0.0f);
        func_0A9008(func_0A6C40(left.half), left.half[6] + D_001F59D0, D_001F59EC, 0.9f, 0.9f);
        break;
    case 1:
        func_0ACCC8(D_001F5A08[D_001F5A00].singleSlot, left.half, 0.0f);
        func_0A9008(func_0A6C40(left.half), left.half[6] + D_001F59D0, D_001F59E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0ACCC8(D_001F5A08[D_001F5A00].leftSlot, left.half, 0.0f);
        func_0ACCC8(D_001F5A08[D_001F5A00].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L05_00204D90, D_001F59E8, D_001F59EC);
        if (available < func_0A7E38(text))
            scale = 0.7f;
        func_0A8118(left.half[0] + D_001F59CC, left.half[6] + D_001F59D0, D_001F59E8, scale, scale);
        func_0ACCC8(D_001F5A08[D_001F5A00].rightSlot, left.half, 0.0f);
        func_0A96B8(right.half[4] + D_001F59CC, right.half[6] + D_001F59D0, D_001F59EC, scale, scale);
        break;
    }
}
