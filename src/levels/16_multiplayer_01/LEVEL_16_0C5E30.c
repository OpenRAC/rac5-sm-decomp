/* RAC5 role
 * Symbol: func_0C5E30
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
 * Evidence: func_0C6428 closes the window and clears the same words,
 *   func_09CD48 sets the panel bit of the record in D_001B4538, and
 *   func_0A50B0 plays a global sound by index. D_001B4508 is the display mode
 *   used by the drawing function of this window, and D_001B4520 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C5E30; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C5E30 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001B4504;
extern int D_001B4508;
extern int D_001B4510;
extern int D_001B4520;
extern int D_001B4524;
extern unsigned char D_001B452C;
extern int D_001B4530;
extern Prompt D_001B4538[];
extern DrawObject D_0027B140;

extern int func_10FA78(int unused);
extern void func_0C6428(int);
extern void func_095210(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_09CD48(unsigned int, int);
extern int func_0A50B0(int index);

void func_0C5E30(int buttons)
{
    int busy = func_10FA78(1);
    unsigned int i;

    if (D_001B4524 != 0) {
        D_001B4524--;
        return;
    }
    D_001B4520 = 0;
    if (D_001B4504 == 0)
        return;
    if (--D_001B4504 == 0) {
        func_0C6428(0);
        return;
    }
    func_095210(&D_0027B140, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001B452C)
        D_001B4510 = 5;
    if (D_001B4510 != 0) {
        D_001B4510--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001B4508) {
    case 0:
        break;
    case 2:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x1000) {
            D_001B4520 = 2;
            func_0A50B0(0);
            func_0A50B0(7);
        }
        break;
    case 1:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x4000) {
            D_001B4520 = 1;
            func_0A50B0(1);
        }
        break;
    case 3:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            D_001B4520 = 2;
        } else if (buttons & 0x8000) {
            func_0A50B0(1);
            func_0A50B0(7);
            D_001B4520 = 1;
        }
        break;
    case 6:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            D_001B4520 = 2;
        } else if (buttons & 0x4000) {
            func_0A50B0(1);
            func_0A50B0(7);
            D_001B4520 = 1;
        }
        break;
    case 5:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            D_001B4520 = 2;
        } else if (buttons & 0x2000) {
            func_0A50B0(1);
            func_0A50B0(7);
            D_001B4520 = 1;
        }
        break;
    case 4:
        func_09CD48(D_001B4538[D_001B4530].panel, 1);
        if (buttons & 0x8000) {
            func_0A50B0(0);
            func_0A50B0(7);
            D_001B4520 = 3;
        } else if (buttons & 0x2000) {
            func_0A50B0(1);
            func_0A50B0(7);
            D_001B4520 = 4;
        }
        break;
    default:
        D_001B4520 = 0;
        break;
    }
}
