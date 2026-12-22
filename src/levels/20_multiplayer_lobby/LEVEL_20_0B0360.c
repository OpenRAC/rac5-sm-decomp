/* RAC5 role
 * Symbol: func_0B0360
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
 * Evidence: func_0B0958 closes the window and clears the same words,
 *   func_087440 sets the panel bit of the record in D_00116C18, and
 *   func_08F6B0 plays a global sound by index. D_00116BE8 is the display mode
 *   used by the drawing function of this window, and D_00116C00 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B0360; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B0360 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_00116BE4;
extern int D_00116BE8;
extern int D_00116BF0;
extern int D_00116C00;
extern int D_00116C04;
extern unsigned char D_00116C0C;
extern int D_00116C10;
extern Prompt D_00116C18[];
extern DrawObject D_0019E980;

extern int func_0E2860(int unused);
extern void func_0B0958(int);
extern void func_07F908(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_087440(unsigned int, int);
extern int func_08F6B0(int index);

void func_0B0360(int buttons)
{
    int busy = func_0E2860(1);
    unsigned int i;

    if (D_00116C04 != 0) {
        D_00116C04--;
        return;
    }
    D_00116C00 = 0;
    if (D_00116BE4 == 0)
        return;
    if (--D_00116BE4 == 0) {
        func_0B0958(0);
        return;
    }
    func_07F908(&D_0019E980, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_00116C0C)
        D_00116BF0 = 5;
    if (D_00116BF0 != 0) {
        D_00116BF0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_00116BE8) {
    case 0:
        break;
    case 2:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x1000) {
            D_00116C00 = 2;
            func_08F6B0(0);
            func_08F6B0(7);
        }
        break;
    case 1:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x4000) {
            D_00116C00 = 1;
            func_08F6B0(1);
        }
        break;
    case 3:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x1000) {
            func_08F6B0(0);
            func_08F6B0(7);
            D_00116C00 = 2;
        } else if (buttons & 0x8000) {
            func_08F6B0(1);
            func_08F6B0(7);
            D_00116C00 = 1;
        }
        break;
    case 6:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x1000) {
            func_08F6B0(0);
            func_08F6B0(7);
            D_00116C00 = 2;
        } else if (buttons & 0x4000) {
            func_08F6B0(1);
            func_08F6B0(7);
            D_00116C00 = 1;
        }
        break;
    case 5:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x1000) {
            func_08F6B0(0);
            func_08F6B0(7);
            D_00116C00 = 2;
        } else if (buttons & 0x2000) {
            func_08F6B0(1);
            func_08F6B0(7);
            D_00116C00 = 1;
        }
        break;
    case 4:
        func_087440(D_00116C18[D_00116C10].panel, 1);
        if (buttons & 0x8000) {
            func_08F6B0(0);
            func_08F6B0(7);
            D_00116C00 = 3;
        } else if (buttons & 0x2000) {
            func_08F6B0(1);
            func_08F6B0(7);
            D_00116C00 = 4;
        }
        break;
    default:
        D_00116C00 = 0;
        break;
    }
}
