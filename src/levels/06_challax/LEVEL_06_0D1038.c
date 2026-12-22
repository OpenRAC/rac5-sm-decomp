/* RAC5 role
 * Symbol: func_0D1038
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
 * Evidence: func_0D1630 closes the window and clears the same words,
 *   func_0A8E28 sets the panel bit of the record in D_001F5588, and
 *   func_0B0848 plays a global sound by index. D_001F5558 is the display mode
 *   used by the drawing function of this window, and D_001F5570 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0D1038; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0D1038 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001F5554;
extern int D_001F5558;
extern int D_001F5560;
extern int D_001F5570;
extern int D_001F5574;
extern unsigned char D_001F557C;
extern int D_001F5580;
extern Prompt D_001F5588[];
extern DrawObject D_00319E40;

extern int func_1292C8(int unused);
extern void func_0D1630(int);
extern void func_0A0850(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0A8E28(unsigned int, int);
extern int func_0B0848(int index);

void func_0D1038(int buttons)
{
    int busy = func_1292C8(1);
    unsigned int i;

    if (D_001F5574 != 0) {
        D_001F5574--;
        return;
    }
    D_001F5570 = 0;
    if (D_001F5554 == 0)
        return;
    if (--D_001F5554 == 0) {
        func_0D1630(0);
        return;
    }
    func_0A0850(&D_00319E40, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001F557C)
        D_001F5560 = 5;
    if (D_001F5560 != 0) {
        D_001F5560--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001F5558) {
    case 0:
        break;
    case 2:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x1000) {
            D_001F5570 = 2;
            func_0B0848(0);
            func_0B0848(7);
        }
        break;
    case 1:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x4000) {
            D_001F5570 = 1;
            func_0B0848(1);
        }
        break;
    case 3:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x1000) {
            func_0B0848(0);
            func_0B0848(7);
            D_001F5570 = 2;
        } else if (buttons & 0x8000) {
            func_0B0848(1);
            func_0B0848(7);
            D_001F5570 = 1;
        }
        break;
    case 6:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x1000) {
            func_0B0848(0);
            func_0B0848(7);
            D_001F5570 = 2;
        } else if (buttons & 0x4000) {
            func_0B0848(1);
            func_0B0848(7);
            D_001F5570 = 1;
        }
        break;
    case 5:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x1000) {
            func_0B0848(0);
            func_0B0848(7);
            D_001F5570 = 2;
        } else if (buttons & 0x2000) {
            func_0B0848(1);
            func_0B0848(7);
            D_001F5570 = 1;
        }
        break;
    case 4:
        func_0A8E28(D_001F5588[D_001F5580].panel, 1);
        if (buttons & 0x8000) {
            func_0B0848(0);
            func_0B0848(7);
            D_001F5570 = 3;
        } else if (buttons & 0x2000) {
            func_0B0848(1);
            func_0B0848(7);
            D_001F5570 = 4;
        }
        break;
    default:
        D_001F5570 = 0;
        break;
    }
}
