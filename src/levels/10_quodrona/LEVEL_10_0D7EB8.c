/* RAC5 role
 * Symbol: func_0D7EB8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0020F688 give the slot numbers passed to
 *   func_0AF820, func_0A9798 returns the centre of a slot rectangle and
 *   func_0ABB60, func_0AAC70 and func_0AC210 draw text at a position with two
 *   scales. D_0020F658 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D7EB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D7EB8 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_0020F674;
extern int D_0020F654;
extern int D_0020F660;
extern unsigned int D_0020F658;
extern int D_0020F680;
extern Row D_0020F688[];
extern unsigned short D_0020F64C;
extern unsigned short D_0020F650;
extern char *D_0020F668;
extern char *D_0020F66C;
extern char D_003364C0[];
extern char D_003364F8[];

extern void func_0A7398(void *p);
extern void func_0A9F98(int mode, float *offsets);
extern void func_0CB458(int a);
extern void func_0AFA50(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A9DB8(unsigned int a);
extern void func_0AC618(void *p);
extern int func_0AF820(int a, unsigned short *r, float f);
extern int func_0A9798(unsigned short *r);
extern void func_0ABB60(short x, short y, char *text, float sx, float sy);
extern void func_0AAC70(short x, short y, char *text, float sx, float sy);
extern void func_0AC210(short x, short y, char *text, float sx, float sy);

void func_0D7EB8(void)
{
    unsigned short r[8];

    if (D_0020F674 != 0) return;
    func_0A7398(D_003364C0);
    func_0A9F98(2, 0);
    if (D_0020F654 == 0) return;
    func_0CB458(0x14);
    func_0AFA50(D_0020F688[D_0020F680].panel, 0xEF, 0x87, D_0020F688[D_0020F680].caption, 0xFFFFFFFF, 0.0f);
    func_0A9DB8(0xFFFFFFFF);
    func_0AC618(D_003364F8);
    if (D_0020F660 != 0) return;
    switch (D_0020F658) {
    case 2:
        func_0AF820(D_0020F688[D_0020F680].singleSlot, r, 0.0f);
        func_0ABB60(func_0A9798(r), r[6] + D_0020F650, D_0020F66C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AF820(D_0020F688[D_0020F680].singleSlot, r, 0.0f);
        func_0ABB60(func_0A9798(r), r[6] + D_0020F650, D_0020F668, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0AF820(D_0020F688[D_0020F680].leftSlot, r, 0.0f);
        func_0AAC70(r[0] + D_0020F64C, r[6] + D_0020F650, D_0020F668, 0.9f, 0.9f);
        func_0AF820(D_0020F688[D_0020F680].rightSlot, r, 0.0f);
        func_0AC210(r[4] + D_0020F64C, r[6] + D_0020F650, D_0020F66C, 0.9f, 0.9f);
        break;
    }
}
