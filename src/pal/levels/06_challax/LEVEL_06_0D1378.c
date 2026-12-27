/* RAC5 role
 * Symbol: func_0D1378
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0D21D0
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
extern unsigned int func_0A4048(char *text);
extern const char D_PAL_L06_00204D90[];
extern int D_001F5574;
extern int D_001F5554;
extern int D_001F5560;
extern unsigned int D_001F5558;
extern int D_001F5580;
extern Row D_001F5588[];
extern unsigned short D_001F554C;
extern unsigned short D_001F5550;
extern char *D_001F5568;
extern char *D_001F556C;
extern char D_00319E40[];
extern char D_00319E78[];

extern void func_0A0A50(void *p);
extern void func_0A3650(int mode, float *offsets);
extern void func_0C4918(int a);
extern void func_0A9108(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A3470(unsigned int a);
extern void func_0A5CD0(void *p);
extern int func_0A8ED8(int a, unsigned short *r, float f);
extern int func_0A2E50(unsigned short *r);
extern void func_0A5218(short x, short y, char *text, float sx, float sy);
extern void func_0A4328(short x, short y, char *text, float sx, float sy);
extern void func_0A58C8(short x, short y, char *text, float sx, float sy);

void func_0D1378(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001F5574 != 0) return;
    func_0A0A50(D_00319E40);
    func_0A3650(2, 0);
    if (D_001F5554 == 0) return;
    func_0C4918(0x10);
    func_0A9108(D_001F5588[D_001F5580].panel, 0xEF, 0x87, D_001F5588[D_001F5580].caption, 0xFFFFFFFF, 0.0f);
    func_0A3470(0xFFFFFFFF);
    func_0A5CD0(D_00319E78);
    if (D_001F5560 != 0) return;
    switch (D_001F5558) {
    case 2:
        func_0A8ED8(D_001F5588[D_001F5580].singleSlot, left.half, 0.0f);
        func_0A5218(func_0A2E50(left.half), left.half[6] + D_001F5550, D_001F556C, 0.9f, 0.9f);
        break;
    case 1:
        func_0A8ED8(D_001F5588[D_001F5580].singleSlot, left.half, 0.0f);
        func_0A5218(func_0A2E50(left.half), left.half[6] + D_001F5550, D_001F5568, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0A8ED8(D_001F5588[D_001F5580].leftSlot, left.half, 0.0f);
        func_0A8ED8(D_001F5588[D_001F5580].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L06_00204D90, D_001F5568, D_001F556C);
        if (available < func_0A4048(text))
            scale = 0.7f;
        func_0A4328(left.half[0] + D_001F554C, left.half[6] + D_001F5550, D_001F5568, scale, scale);
        func_0A8ED8(D_001F5588[D_001F5580].rightSlot, left.half, 0.0f);
        func_0A58C8(right.half[4] + D_001F554C, right.half[6] + D_001F5550, D_001F556C, scale, scale);
        break;
    }
}
