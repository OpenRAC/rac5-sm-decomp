/* RAC5 role
 * Symbol: func_0DC328
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0021FB48 give the slot numbers passed to
 *   func_0B3958, func_0AD890 returns the centre of a slot rectangle and
 *   func_0AFC98, func_0AEDA8 and func_0B0348 draw text at a position with two
 *   scales. D_0021FB18 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DC328; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DC328 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_0021FB34;
extern int D_0021FB14;
extern int D_0021FB20;
extern unsigned int D_0021FB18;
extern int D_0021FB40;
extern Row D_0021FB48[];
extern unsigned short D_0021FB0C;
extern unsigned short D_0021FB10;
extern char *D_0021FB28;
extern char *D_0021FB2C;
extern char D_003478C0[];
extern char D_003478F8[];

extern void func_0AB490(void *p);
extern void func_0AE0D0(int mode, float *offsets);
extern void func_0CF830(int a);
extern void func_0B3B88(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0ADEF0(unsigned int a);
extern void func_0B0750(void *p);
extern int func_0B3958(int a, unsigned short *r, float f);
extern int func_0AD890(unsigned short *r);
extern void func_0AFC98(short x, short y, char *text, float sx, float sy);
extern void func_0AEDA8(short x, short y, char *text, float sx, float sy);
extern void func_0B0348(short x, short y, char *text, float sx, float sy);

void func_0DC328(void)
{
    unsigned short r[8];

    if (D_0021FB34 != 0) return;
    func_0AB490(D_003478C0);
    func_0AE0D0(2, 0);
    if (D_0021FB14 == 0) return;
    func_0CF830(0x14);
    func_0B3B88(D_0021FB48[D_0021FB40].panel, 0xEF, 0x87, D_0021FB48[D_0021FB40].caption, 0xFFFFFFFF, 0.0f);
    func_0ADEF0(0xFFFFFFFF);
    func_0B0750(D_003478F8);
    if (D_0021FB20 != 0) return;
    switch (D_0021FB18) {
    case 2:
        func_0B3958(D_0021FB48[D_0021FB40].singleSlot, r, 0.0f);
        func_0AFC98(func_0AD890(r), r[6] + D_0021FB10, D_0021FB2C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B3958(D_0021FB48[D_0021FB40].singleSlot, r, 0.0f);
        func_0AFC98(func_0AD890(r), r[6] + D_0021FB10, D_0021FB28, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0B3958(D_0021FB48[D_0021FB40].leftSlot, r, 0.0f);
        func_0AEDA8(r[0] + D_0021FB0C, r[6] + D_0021FB10, D_0021FB28, 0.9f, 0.9f);
        func_0B3958(D_0021FB48[D_0021FB40].rightSlot, r, 0.0f);
        func_0B0348(r[4] + D_0021FB0C, r[6] + D_0021FB10, D_0021FB2C, 0.9f, 0.9f);
        break;
    }
}
