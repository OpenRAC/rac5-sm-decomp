/* RAC5 role
 * Symbol: func_0D8AD8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0021A988 give the slot numbers passed to
 *   func_0B0708, func_0AA680 returns the centre of a slot rectangle and
 *   func_0ACA48, func_0ABB58 and func_0AD0F8 draw text at a position with two
 *   scales. D_0021A958 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D8AD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D8AD8 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_0021A974;
extern int D_0021A954;
extern int D_0021A960;
extern unsigned int D_0021A958;
extern int D_0021A980;
extern Row D_0021A988[];
extern unsigned short D_0021A94C;
extern unsigned short D_0021A950;
extern char *D_0021A968;
extern char *D_0021A96C;
extern char D_003429C0[];
extern char D_003429F8[];

extern void func_0A8280(void *p);
extern void func_0AAE80(int mode, float *offsets);
extern void func_0CC078(int a);
extern void func_0B0938(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0AACA0(unsigned int a);
extern void func_0AD500(void *p);
extern int func_0B0708(int a, unsigned short *r, float f);
extern int func_0AA680(unsigned short *r);
extern void func_0ACA48(short x, short y, char *text, float sx, float sy);
extern void func_0ABB58(short x, short y, char *text, float sx, float sy);
extern void func_0AD0F8(short x, short y, char *text, float sx, float sy);

void func_0D8AD8(void)
{
    unsigned short r[8];

    if (D_0021A974 != 0) return;
    func_0A8280(D_003429C0);
    func_0AAE80(2, 0);
    if (D_0021A954 == 0) return;
    func_0CC078(0x14);
    func_0B0938(D_0021A988[D_0021A980].panel, 0xEF, 0x87, D_0021A988[D_0021A980].caption, 0xFFFFFFFF, 0.0f);
    func_0AACA0(0xFFFFFFFF);
    func_0AD500(D_003429F8);
    if (D_0021A960 != 0) return;
    switch (D_0021A958) {
    case 2:
        func_0B0708(D_0021A988[D_0021A980].singleSlot, r, 0.0f);
        func_0ACA48(func_0AA680(r), r[6] + D_0021A950, D_0021A96C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B0708(D_0021A988[D_0021A980].singleSlot, r, 0.0f);
        func_0ACA48(func_0AA680(r), r[6] + D_0021A950, D_0021A968, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0B0708(D_0021A988[D_0021A980].leftSlot, r, 0.0f);
        func_0ABB58(r[0] + D_0021A94C, r[6] + D_0021A950, D_0021A968, 0.9f, 0.9f);
        func_0B0708(D_0021A988[D_0021A980].rightSlot, r, 0.0f);
        func_0AD0F8(r[4] + D_0021A94C, r[6] + D_0021A950, D_0021A96C, 0.9f, 0.9f);
        break;
    }
}
