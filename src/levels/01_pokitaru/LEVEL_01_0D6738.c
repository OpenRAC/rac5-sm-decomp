/* RAC5 role
 * Symbol: func_0D6738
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
 * Evidence: func_0D6D30 closes the window and clears the same words,
 *   func_0AE658 sets the panel bit of the record in D_00206688, and
 *   func_0B6020 plays a global sound by index. D_00206658 is the display mode
 *   used by the drawing function of this window, and D_00206670 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D6738; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D6738 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_00206654;
extern int D_00206658;
extern int D_00206660;
extern int D_00206670;
extern int D_00206674;
extern unsigned char D_0020667C;
extern int D_00206680;
extern Prompt D_00206688[];
extern DrawObject D_0032D0C0;

extern int func_132BF8(int unused);
extern void func_0D6D30(int);
extern void func_0A6080(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0AE658(unsigned int, int);
extern int func_0B6020(int index);

void func_0D6738(int buttons)
{
    int busy = func_132BF8(1);
    unsigned int i;

    if (D_00206674 != 0) {
        D_00206674--;
        return;
    }
    D_00206670 = 0;
    if (D_00206654 == 0)
        return;
    if (--D_00206654 == 0) {
        func_0D6D30(0);
        return;
    }
    func_0A6080(&D_0032D0C0, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0020667C)
        D_00206660 = 5;
    if (D_00206660 != 0) {
        D_00206660--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_00206658) {
    case 0:
        break;
    case 2:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x1000) {
            D_00206670 = 2;
            func_0B6020(0);
            func_0B6020(7);
        }
        break;
    case 1:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x4000) {
            D_00206670 = 1;
            func_0B6020(1);
        }
        break;
    case 3:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            D_00206670 = 2;
        } else if (buttons & 0x8000) {
            func_0B6020(1);
            func_0B6020(7);
            D_00206670 = 1;
        }
        break;
    case 6:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            D_00206670 = 2;
        } else if (buttons & 0x4000) {
            func_0B6020(1);
            func_0B6020(7);
            D_00206670 = 1;
        }
        break;
    case 5:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            D_00206670 = 2;
        } else if (buttons & 0x2000) {
            func_0B6020(1);
            func_0B6020(7);
            D_00206670 = 1;
        }
        break;
    case 4:
        func_0AE658(D_00206688[D_00206680].panel, 1);
        if (buttons & 0x8000) {
            func_0B6020(0);
            func_0B6020(7);
            D_00206670 = 3;
        } else if (buttons & 0x2000) {
            func_0B6020(1);
            func_0B6020(7);
            D_00206670 = 4;
        }
        break;
    default:
        D_00206670 = 0;
        break;
    }
}
