/* RAC5 role
 * Symbol: func_0DBFE8
 * Name: UpdatePrompt
 * Kind: descriptive
 * Subsystem: Menus / Prompt window
 * Confidence: high
 * Behavior: Updates the active prompt window for one frame. A start delay is
 *   counted down first; then the result is cleared and the remaining display
 *   time is counted down, which closes the prompt when it reaches zero. While
 *   the prompt is shown it draws the fade and, by display mode, marks the
 *   panel and turns the pressed button bits into a result from 1 to 4, with a
 *   sound for each answer.
 * Evidence: func_0DC5E0 closes the window and clears the same words,
 *   func_0B38A8 sets the panel bit of the record in D_0021FB48, and
 *   func_0BB828 plays a global sound by index. D_0021FB18 is the display mode
 *   used by the drawing function of this window, and D_0021FB30 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DBFE8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DBFE8 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0021FB14;
extern int D_0021FB18;
extern int D_0021FB20;
extern int D_0021FB30;
extern int D_0021FB34;
extern unsigned char D_0021FB3C;
extern int D_0021FB40;
extern Prompt D_0021FB48[];
extern DrawObject D_003478C0;

extern int func_13F078(int unused);
extern void func_0DC5E0(int);
extern void func_0AB290(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0B38A8(unsigned int, int);
extern int func_0BB828(int index);

void func_0DBFE8(int buttons)
{
    int busy = func_13F078(1);
    unsigned int i;

    if (D_0021FB34 != 0) {
        D_0021FB34--;
        return;
    }
    D_0021FB30 = 0;
    if (D_0021FB14 == 0)
        return;
    if (--D_0021FB14 == 0) {
        func_0DC5E0(0);
        return;
    }
    func_0AB290(&D_003478C0, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0021FB3C)
        D_0021FB20 = 5;
    if (D_0021FB20 != 0) {
        D_0021FB20--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0021FB18) {
    case 0:
        break;
    case 2:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x1000) {
            D_0021FB30 = 2;
            func_0BB828(0);
            func_0BB828(7);
        }
        break;
    case 1:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x4000) {
            D_0021FB30 = 1;
            func_0BB828(1);
        }
        break;
    case 3:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x1000) {
            func_0BB828(0);
            func_0BB828(7);
            D_0021FB30 = 2;
        } else if (buttons & 0x8000) {
            func_0BB828(1);
            func_0BB828(7);
            D_0021FB30 = 1;
        }
        break;
    case 6:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x1000) {
            func_0BB828(0);
            func_0BB828(7);
            D_0021FB30 = 2;
        } else if (buttons & 0x4000) {
            func_0BB828(1);
            func_0BB828(7);
            D_0021FB30 = 1;
        }
        break;
    case 5:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x1000) {
            func_0BB828(0);
            func_0BB828(7);
            D_0021FB30 = 2;
        } else if (buttons & 0x2000) {
            func_0BB828(1);
            func_0BB828(7);
            D_0021FB30 = 1;
        }
        break;
    case 4:
        func_0B38A8(D_0021FB48[D_0021FB40].panel, 1);
        if (buttons & 0x8000) {
            func_0BB828(0);
            func_0BB828(7);
            D_0021FB30 = 3;
        } else if (buttons & 0x2000) {
            func_0BB828(1);
            func_0BB828(7);
            D_0021FB30 = 4;
        }
        break;
    default:
        D_0021FB30 = 0;
        break;
    }
}
