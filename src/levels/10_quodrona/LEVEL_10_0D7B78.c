/* RAC5 role
 * Symbol: func_0D7B78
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
 * Evidence: func_0D8170 closes the window and clears the same words,
 *   func_0AF770 sets the panel bit of the record in D_0020F688, and
 *   func_0B71F8 plays a global sound by index. D_0020F658 is the display mode
 *   used by the drawing function of this window, and D_0020F670 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D7B78; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D7B78 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0020F654;
extern int D_0020F658;
extern int D_0020F660;
extern int D_0020F670;
extern int D_0020F674;
extern unsigned char D_0020F67C;
extern int D_0020F680;
extern Prompt D_0020F688[];
extern DrawObject D_003364C0;

extern int func_130A58(int unused);
extern void func_0D8170(int);
extern void func_0A7198(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0AF770(unsigned int, int);
extern int func_0B71F8(int index);

void func_0D7B78(int buttons)
{
    int busy = func_130A58(1);
    unsigned int i;

    if (D_0020F674 != 0) {
        D_0020F674--;
        return;
    }
    D_0020F670 = 0;
    if (D_0020F654 == 0)
        return;
    if (--D_0020F654 == 0) {
        func_0D8170(0);
        return;
    }
    func_0A7198(&D_003364C0, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0020F67C)
        D_0020F660 = 5;
    if (D_0020F660 != 0) {
        D_0020F660--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0020F658) {
    case 0:
        break;
    case 2:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x1000) {
            D_0020F670 = 2;
            func_0B71F8(0);
            func_0B71F8(7);
        }
        break;
    case 1:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x4000) {
            D_0020F670 = 1;
            func_0B71F8(1);
        }
        break;
    case 3:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x1000) {
            func_0B71F8(0);
            func_0B71F8(7);
            D_0020F670 = 2;
        } else if (buttons & 0x8000) {
            func_0B71F8(1);
            func_0B71F8(7);
            D_0020F670 = 1;
        }
        break;
    case 6:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x1000) {
            func_0B71F8(0);
            func_0B71F8(7);
            D_0020F670 = 2;
        } else if (buttons & 0x4000) {
            func_0B71F8(1);
            func_0B71F8(7);
            D_0020F670 = 1;
        }
        break;
    case 5:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x1000) {
            func_0B71F8(0);
            func_0B71F8(7);
            D_0020F670 = 2;
        } else if (buttons & 0x2000) {
            func_0B71F8(1);
            func_0B71F8(7);
            D_0020F670 = 1;
        }
        break;
    case 4:
        func_0AF770(D_0020F688[D_0020F680].panel, 1);
        if (buttons & 0x8000) {
            func_0B71F8(0);
            func_0B71F8(7);
            D_0020F670 = 3;
        } else if (buttons & 0x2000) {
            func_0B71F8(1);
            func_0B71F8(7);
            D_0020F670 = 4;
        }
        break;
    default:
        D_0020F670 = 0;
        break;
    }
}
