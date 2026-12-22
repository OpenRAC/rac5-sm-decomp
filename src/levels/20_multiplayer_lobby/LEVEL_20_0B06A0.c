/* RAC5 role
 * Symbol: func_0B06A0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_00116C18 give the slot numbers passed to
 *   func_0874F0, func_081408 returns the centre of a slot rectangle and
 *   func_083830, func_082940 and func_083EE0 draw text at a position with two
 *   scales. D_00116BE8 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B06A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B06A0 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_00116C04;
extern int D_00116BE4;
extern int D_00116BF0;
extern unsigned int D_00116BE8;
extern int D_00116C10;
extern Row D_00116C18[];
extern unsigned short D_00116BDC;
extern unsigned short D_00116BE0;
extern char *D_00116BF8;
extern char *D_00116BFC;
extern char D_0019E980[];
extern char D_0019E9B8[];

extern void func_07FB10(void *p);
extern void func_081C38(int mode, float *offsets);
extern void func_0A3910(int a);
extern void func_087720(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_081A58(unsigned int a);
extern void func_0842E8(void *p);
extern int func_0874F0(int a, unsigned short *r, float f);
extern int func_081408(unsigned short *r);
extern void func_083830(short x, short y, char *text, float sx, float sy);
extern void func_082940(short x, short y, char *text, float sx, float sy);
extern void func_083EE0(short x, short y, char *text, float sx, float sy);

void func_0B06A0(void)
{
    unsigned short r[8];

    if (D_00116C04 != 0) return;
    func_07FB10(D_0019E980);
    func_081C38(2, 0);
    if (D_00116BE4 == 0) return;
    func_0A3910(0x14);
    func_087720(D_00116C18[D_00116C10].panel, 0xEF, 0x87, D_00116C18[D_00116C10].caption, 0xFFFFFFFF, 0.0f);
    func_081A58(0xFFFFFFFF);
    func_0842E8(D_0019E9B8);
    if (D_00116BF0 != 0) return;
    switch (D_00116BE8) {
    case 2:
        func_0874F0(D_00116C18[D_00116C10].singleSlot, r, 0.0f);
        func_083830(func_081408(r), r[6] + D_00116BE0, D_00116BFC, 0.9f, 0.9f);
        break;
    case 1:
        func_0874F0(D_00116C18[D_00116C10].singleSlot, r, 0.0f);
        func_083830(func_081408(r), r[6] + D_00116BE0, D_00116BF8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0874F0(D_00116C18[D_00116C10].leftSlot, r, 0.0f);
        func_082940(r[0] + D_00116BDC, r[6] + D_00116BE0, D_00116BF8, 0.9f, 0.9f);
        func_0874F0(D_00116C18[D_00116C10].rightSlot, r, 0.0f);
        func_083EE0(r[4] + D_00116BDC, r[6] + D_00116BE0, D_00116BFC, 0.9f, 0.9f);
        break;
    }
}
