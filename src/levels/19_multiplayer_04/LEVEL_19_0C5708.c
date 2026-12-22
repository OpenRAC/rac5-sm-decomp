/* RAC5 role
 * Symbol: func_0C5708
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
 * Evidence: func_0C5D00 closes the window and clears the same words,
 *   func_09C5D8 sets the panel bit of the record in D_001B56B8, and
 *   func_0A4928 plays a global sound by index. D_001B5688 is the display mode
 *   used by the drawing function of this window, and D_001B56A0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C5708; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C5708 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001B5684;
extern int D_001B5688;
extern int D_001B5690;
extern int D_001B56A0;
extern int D_001B56A4;
extern unsigned char D_001B56AC;
extern int D_001B56B0;
extern Prompt D_001B56B8[];
extern DrawObject D_0027B2C0;

extern int func_110118(int unused);
extern void func_0C5D00(int);
extern void func_094AA0(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_09C5D8(unsigned int, int);
extern int func_0A4928(int index);

void func_0C5708(int buttons)
{
    int busy = func_110118(1);
    unsigned int i;

    if (D_001B56A4 != 0) {
        D_001B56A4--;
        return;
    }
    D_001B56A0 = 0;
    if (D_001B5684 == 0)
        return;
    if (--D_001B5684 == 0) {
        func_0C5D00(0);
        return;
    }
    func_094AA0(&D_0027B2C0, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001B56AC)
        D_001B5690 = 5;
    if (D_001B5690 != 0) {
        D_001B5690--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001B5688) {
    case 0:
        break;
    case 2:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x1000) {
            D_001B56A0 = 2;
            func_0A4928(0);
            func_0A4928(7);
        }
        break;
    case 1:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x4000) {
            D_001B56A0 = 1;
            func_0A4928(1);
        }
        break;
    case 3:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            D_001B56A0 = 2;
        } else if (buttons & 0x8000) {
            func_0A4928(1);
            func_0A4928(7);
            D_001B56A0 = 1;
        }
        break;
    case 6:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            D_001B56A0 = 2;
        } else if (buttons & 0x4000) {
            func_0A4928(1);
            func_0A4928(7);
            D_001B56A0 = 1;
        }
        break;
    case 5:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            D_001B56A0 = 2;
        } else if (buttons & 0x2000) {
            func_0A4928(1);
            func_0A4928(7);
            D_001B56A0 = 1;
        }
        break;
    case 4:
        func_09C5D8(D_001B56B8[D_001B56B0].panel, 1);
        if (buttons & 0x8000) {
            func_0A4928(0);
            func_0A4928(7);
            D_001B56A0 = 3;
        } else if (buttons & 0x2000) {
            func_0A4928(1);
            func_0A4928(7);
            D_001B56A0 = 4;
        }
        break;
    default:
        D_001B56A0 = 0;
        break;
    }
}
