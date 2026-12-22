/* RAC5 role
 * Symbol: func_0C5148
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001B59B8 give the slot numbers passed to
 *   func_09BE08, func_095D20 returns the centre of a slot rectangle and
 *   func_098148, func_097258 and func_0987F8 draw text at a position with two
 *   scales. D_001B5988 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C5148; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C5148 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001B59A4;
extern int D_001B5984;
extern int D_001B5990;
extern unsigned int D_001B5988;
extern int D_001B59B0;
extern Row D_001B59B8[];
extern unsigned short D_001B597C;
extern unsigned short D_001B5980;
extern char *D_001B5998;
extern char *D_001B599C;
extern char D_0027B4C0[];
extern char D_0027B4F8[];

extern void func_094428(void *p);
extern void func_096550(int mode, float *offsets);
extern void func_0B83B8(int a);
extern void func_09C038(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_096370(unsigned int a);
extern void func_098C00(void *p);
extern int func_09BE08(int a, unsigned short *r, float f);
extern int func_095D20(unsigned short *r);
extern void func_098148(short x, short y, char *text, float sx, float sy);
extern void func_097258(short x, short y, char *text, float sx, float sy);
extern void func_0987F8(short x, short y, char *text, float sx, float sy);

void func_0C5148(void)
{
    unsigned short r[8];

    if (D_001B59A4 != 0) return;
    func_094428(D_0027B4C0);
    func_096550(2, 0);
    if (D_001B5984 == 0) return;
    func_0B83B8(0x14);
    func_09C038(D_001B59B8[D_001B59B0].panel, 0xEF, 0x87, D_001B59B8[D_001B59B0].caption, 0xFFFFFFFF, 0.0f);
    func_096370(0xFFFFFFFF);
    func_098C00(D_0027B4F8);
    if (D_001B5990 != 0) return;
    switch (D_001B5988) {
    case 2:
        func_09BE08(D_001B59B8[D_001B59B0].singleSlot, r, 0.0f);
        func_098148(func_095D20(r), r[6] + D_001B5980, D_001B599C, 0.9f, 0.9f);
        break;
    case 1:
        func_09BE08(D_001B59B8[D_001B59B0].singleSlot, r, 0.0f);
        func_098148(func_095D20(r), r[6] + D_001B5980, D_001B5998, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_09BE08(D_001B59B8[D_001B59B0].leftSlot, r, 0.0f);
        func_097258(r[0] + D_001B597C, r[6] + D_001B5980, D_001B5998, 0.9f, 0.9f);
        func_09BE08(D_001B59B8[D_001B59B0].rightSlot, r, 0.0f);
        func_0987F8(r[4] + D_001B597C, r[6] + D_001B5980, D_001B599C, 0.9f, 0.9f);
        break;
    }
}
