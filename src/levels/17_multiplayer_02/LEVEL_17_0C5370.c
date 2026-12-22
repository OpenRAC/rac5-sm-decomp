/* RAC5 role
 * Symbol: func_0C5370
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
 * Evidence: func_0C5968 closes the window and clears the same words,
 *   func_09C240 sets the panel bit of the record in D_001A7B38, and
 *   func_0A4590 plays a global sound by index. D_001A7B08 is the display mode
 *   used by the drawing function of this window, and D_001A7B20 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C5370; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C5370 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001A7B04;
extern int D_001A7B08;
extern int D_001A7B10;
extern int D_001A7B20;
extern int D_001A7B24;
extern unsigned char D_001A7B2C;
extern int D_001A7B30;
extern Prompt D_001A7B38[];
extern DrawObject D_0026C440;

extern int func_10EFF0(int unused);
extern void func_0C5968(int);
extern void func_094708(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_09C240(unsigned int, int);
extern int func_0A4590(int index);

void func_0C5370(int buttons)
{
    int busy = func_10EFF0(1);
    unsigned int i;

    if (D_001A7B24 != 0) {
        D_001A7B24--;
        return;
    }
    D_001A7B20 = 0;
    if (D_001A7B04 == 0)
        return;
    if (--D_001A7B04 == 0) {
        func_0C5968(0);
        return;
    }
    func_094708(&D_0026C440, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001A7B2C)
        D_001A7B10 = 5;
    if (D_001A7B10 != 0) {
        D_001A7B10--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001A7B08) {
    case 0:
        break;
    case 2:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x1000) {
            D_001A7B20 = 2;
            func_0A4590(0);
            func_0A4590(7);
        }
        break;
    case 1:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x4000) {
            D_001A7B20 = 1;
            func_0A4590(1);
        }
        break;
    case 3:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x1000) {
            func_0A4590(0);
            func_0A4590(7);
            D_001A7B20 = 2;
        } else if (buttons & 0x8000) {
            func_0A4590(1);
            func_0A4590(7);
            D_001A7B20 = 1;
        }
        break;
    case 6:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x1000) {
            func_0A4590(0);
            func_0A4590(7);
            D_001A7B20 = 2;
        } else if (buttons & 0x4000) {
            func_0A4590(1);
            func_0A4590(7);
            D_001A7B20 = 1;
        }
        break;
    case 5:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x1000) {
            func_0A4590(0);
            func_0A4590(7);
            D_001A7B20 = 2;
        } else if (buttons & 0x2000) {
            func_0A4590(1);
            func_0A4590(7);
            D_001A7B20 = 1;
        }
        break;
    case 4:
        func_09C240(D_001A7B38[D_001A7B30].panel, 1);
        if (buttons & 0x8000) {
            func_0A4590(0);
            func_0A4590(7);
            D_001A7B20 = 3;
        } else if (buttons & 0x2000) {
            func_0A4590(1);
            func_0A4590(7);
            D_001A7B20 = 4;
        }
        break;
    default:
        D_001A7B20 = 0;
        break;
    }
}
