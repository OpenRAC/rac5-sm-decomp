/* RAC5 role
 * Symbol: func_0CD568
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
 * Evidence: func_0CDB60 closes the window and clears the same words,
 *   func_0A53C8 sets the panel bit of the record in D_001D9A88, and
 *   func_0ACDE8 plays a global sound by index. D_001D9A58 is the display mode
 *   used by the drawing function of this window, and D_001D9A70 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CD568; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CD568 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001D9A54;
extern int D_001D9A58;
extern int D_001D9A60;
extern int D_001D9A70;
extern int D_001D9A74;
extern unsigned char D_001D9A7C;
extern int D_001D9A80;
extern Prompt D_001D9A88[];
extern DrawObject D_002FE500;

extern int func_124370(int unused);
extern void func_0CDB60(int);
extern void func_09CDE8(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0A53C8(unsigned int, int);
extern int func_0ACDE8(int index);

void func_0CD568(int buttons)
{
    int busy = func_124370(1);
    unsigned int i;

    if (D_001D9A74 != 0) {
        D_001D9A74--;
        return;
    }
    D_001D9A70 = 0;
    if (D_001D9A54 == 0)
        return;
    if (--D_001D9A54 == 0) {
        func_0CDB60(0);
        return;
    }
    func_09CDE8(&D_002FE500, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001D9A7C)
        D_001D9A60 = 5;
    if (D_001D9A60 != 0) {
        D_001D9A60--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001D9A58) {
    case 0:
        break;
    case 2:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x1000) {
            D_001D9A70 = 2;
            func_0ACDE8(0);
            func_0ACDE8(7);
        }
        break;
    case 1:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x4000) {
            D_001D9A70 = 1;
            func_0ACDE8(1);
        }
        break;
    case 3:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x1000) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            D_001D9A70 = 2;
        } else if (buttons & 0x8000) {
            func_0ACDE8(1);
            func_0ACDE8(7);
            D_001D9A70 = 1;
        }
        break;
    case 6:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x1000) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            D_001D9A70 = 2;
        } else if (buttons & 0x4000) {
            func_0ACDE8(1);
            func_0ACDE8(7);
            D_001D9A70 = 1;
        }
        break;
    case 5:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x1000) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            D_001D9A70 = 2;
        } else if (buttons & 0x2000) {
            func_0ACDE8(1);
            func_0ACDE8(7);
            D_001D9A70 = 1;
        }
        break;
    case 4:
        func_0A53C8(D_001D9A88[D_001D9A80].panel, 1);
        if (buttons & 0x8000) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            D_001D9A70 = 3;
        } else if (buttons & 0x2000) {
            func_0ACDE8(1);
            func_0ACDE8(7);
            D_001D9A70 = 4;
        }
        break;
    default:
        D_001D9A70 = 0;
        break;
    }
}
