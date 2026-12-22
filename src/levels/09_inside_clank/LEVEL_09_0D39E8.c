/* RAC5 role
 * Symbol: func_0D39E8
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
 * Evidence: func_0D3FE0 closes the window and clears the same words,
 *   func_0AB908 sets the panel bit of the record in D_001F0488, and
 *   func_0B32D0 plays a global sound by index. D_001F0458 is the display mode
 *   used by the drawing function of this window, and D_001F0470 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D39E8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D39E8 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001F0454;
extern int D_001F0458;
extern int D_001F0460;
extern int D_001F0470;
extern int D_001F0474;
extern unsigned char D_001F047C;
extern int D_001F0480;
extern Prompt D_001F0488[];
extern DrawObject D_00314840;

extern int func_12BB90(int unused);
extern void func_0D3FE0(int);
extern void func_0A3330(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0AB908(unsigned int, int);
extern int func_0B32D0(int index);

void func_0D39E8(int buttons)
{
    int busy = func_12BB90(1);
    unsigned int i;

    if (D_001F0474 != 0) {
        D_001F0474--;
        return;
    }
    D_001F0470 = 0;
    if (D_001F0454 == 0)
        return;
    if (--D_001F0454 == 0) {
        func_0D3FE0(0);
        return;
    }
    func_0A3330(&D_00314840, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001F047C)
        D_001F0460 = 5;
    if (D_001F0460 != 0) {
        D_001F0460--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001F0458) {
    case 0:
        break;
    case 2:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x1000) {
            D_001F0470 = 2;
            func_0B32D0(0);
            func_0B32D0(7);
        }
        break;
    case 1:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x4000) {
            D_001F0470 = 1;
            func_0B32D0(1);
        }
        break;
    case 3:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x1000) {
            func_0B32D0(0);
            func_0B32D0(7);
            D_001F0470 = 2;
        } else if (buttons & 0x8000) {
            func_0B32D0(1);
            func_0B32D0(7);
            D_001F0470 = 1;
        }
        break;
    case 6:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x1000) {
            func_0B32D0(0);
            func_0B32D0(7);
            D_001F0470 = 2;
        } else if (buttons & 0x4000) {
            func_0B32D0(1);
            func_0B32D0(7);
            D_001F0470 = 1;
        }
        break;
    case 5:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x1000) {
            func_0B32D0(0);
            func_0B32D0(7);
            D_001F0470 = 2;
        } else if (buttons & 0x2000) {
            func_0B32D0(1);
            func_0B32D0(7);
            D_001F0470 = 1;
        }
        break;
    case 4:
        func_0AB908(D_001F0488[D_001F0480].panel, 1);
        if (buttons & 0x8000) {
            func_0B32D0(0);
            func_0B32D0(7);
            D_001F0470 = 3;
        } else if (buttons & 0x2000) {
            func_0B32D0(1);
            func_0B32D0(7);
            D_001F0470 = 4;
        }
        break;
    default:
        D_001F0470 = 0;
        break;
    }
}
