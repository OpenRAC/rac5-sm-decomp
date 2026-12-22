/* RAC5 role
 * Symbol: func_0C4C78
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
 * Evidence: func_0C5270 closes the window and clears the same words,
 *   func_09CC68 sets the panel bit of the record in D_00165A08, and
 *   func_0A4570 plays a global sound by index. D_001659D8 is the display mode
 *   used by the drawing function of this window, and D_001659F0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C4C78; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C4C78 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001659D4;
extern int D_001659D8;
extern int D_001659E0;
extern int D_001659F0;
extern int D_001659F4;
extern unsigned char D_001659FC;
extern int D_00165A00;
extern Prompt D_00165A08[];
extern DrawObject D_00282C80;

extern int func_10A0C8(int unused);
extern void func_0C5270(int);
extern void func_094688(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_09CC68(unsigned int, int);
extern int func_0A4570(int index);

void func_0C4C78(int buttons)
{
    int busy = func_10A0C8(1);
    unsigned int i;

    if (D_001659F4 != 0) {
        D_001659F4--;
        return;
    }
    D_001659F0 = 0;
    if (D_001659D4 == 0)
        return;
    if (--D_001659D4 == 0) {
        func_0C5270(0);
        return;
    }
    func_094688(&D_00282C80, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001659FC)
        D_001659E0 = 5;
    if (D_001659E0 != 0) {
        D_001659E0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001659D8) {
    case 0:
        break;
    case 2:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x1000) {
            D_001659F0 = 2;
            func_0A4570(0);
            func_0A4570(7);
        }
        break;
    case 1:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x4000) {
            D_001659F0 = 1;
            func_0A4570(1);
        }
        break;
    case 3:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x1000) {
            func_0A4570(0);
            func_0A4570(7);
            D_001659F0 = 2;
        } else if (buttons & 0x8000) {
            func_0A4570(1);
            func_0A4570(7);
            D_001659F0 = 1;
        }
        break;
    case 6:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x1000) {
            func_0A4570(0);
            func_0A4570(7);
            D_001659F0 = 2;
        } else if (buttons & 0x4000) {
            func_0A4570(1);
            func_0A4570(7);
            D_001659F0 = 1;
        }
        break;
    case 5:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x1000) {
            func_0A4570(0);
            func_0A4570(7);
            D_001659F0 = 2;
        } else if (buttons & 0x2000) {
            func_0A4570(1);
            func_0A4570(7);
            D_001659F0 = 1;
        }
        break;
    case 4:
        func_09CC68(D_00165A08[D_00165A00].panel, 1);
        if (buttons & 0x8000) {
            func_0A4570(0);
            func_0A4570(7);
            D_001659F0 = 3;
        } else if (buttons & 0x2000) {
            func_0A4570(1);
            func_0A4570(7);
            D_001659F0 = 4;
        }
        break;
    default:
        D_001659F0 = 0;
        break;
    }
}
