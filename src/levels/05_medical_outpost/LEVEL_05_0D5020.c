/* RAC5 role
 * Symbol: func_0D5020
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001F5A08 give the slot numbers passed to
 *   func_0ACCC8, func_0A6C40 returns the centre of a slot rectangle and
 *   func_0A9008, func_0A8118 and func_0A96B8 draw text at a position with two
 *   scales. D_001F59D8 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D5020; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D5020 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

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
    unsigned short r[8];

    if (D_001F59F4 != 0) return;
    func_0A4840(D_00318F80);
    func_0A7440(2, 0);
    if (D_001F59D4 == 0) return;
    func_0C85C0(0x14);
    func_0ACEF8(D_001F5A08[D_001F5A00].panel, 0xEF, 0x87, D_001F5A08[D_001F5A00].caption, 0xFFFFFFFF, 0.0f);
    func_0A7260(0xFFFFFFFF);
    func_0A9AC0(D_00318FB8);
    if (D_001F59E0 != 0) return;
    switch (D_001F59D8) {
    case 2:
        func_0ACCC8(D_001F5A08[D_001F5A00].singleSlot, r, 0.0f);
        func_0A9008(func_0A6C40(r), r[6] + D_001F59D0, D_001F59EC, 0.9f, 0.9f);
        break;
    case 1:
        func_0ACCC8(D_001F5A08[D_001F5A00].singleSlot, r, 0.0f);
        func_0A9008(func_0A6C40(r), r[6] + D_001F59D0, D_001F59E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0ACCC8(D_001F5A08[D_001F5A00].leftSlot, r, 0.0f);
        func_0A8118(r[0] + D_001F59CC, r[6] + D_001F59D0, D_001F59E8, 0.9f, 0.9f);
        func_0ACCC8(D_001F5A08[D_001F5A00].rightSlot, r, 0.0f);
        func_0A96B8(r[4] + D_001F59CC, r[6] + D_001F59D0, D_001F59EC, 0.9f, 0.9f);
        break;
    }
}
