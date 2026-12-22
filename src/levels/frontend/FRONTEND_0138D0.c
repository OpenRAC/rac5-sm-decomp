/* RAC5 role
 * Symbol: func_0138D0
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
 * Evidence: func_013EC0 closes the window and clears the same words,
 *   func_00FF68 sets the panel bit of the record in D_000301C0, and
 *   func_0145C8 plays a global sound by index. D_00030190 is the display mode
 *   used by the drawing function of this window, and D_000301A8 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x0138D0; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x0138D0 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0003018C;
extern int D_00030190;
extern int D_00030198;
extern int D_000301A8;
extern int D_000301AC;
extern unsigned char D_000301B4;
extern int D_000301B8;
extern Prompt D_000301C0[];
extern DrawObject D_0012D230;

extern int func_0205B8(int unused);
extern void func_013EC0(int);
extern void func_00AC18(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_00FF68(unsigned int, int);
extern int func_0145C8(int index);

void func_0138D0(int buttons)
{
    int busy = func_0205B8(1);
    unsigned int i;

    if (D_000301AC != 0) {
        D_000301AC--;
        return;
    }
    D_000301A8 = 0;
    if (D_0003018C == 0)
        return;
    if (--D_0003018C == 0) {
        func_013EC0(0);
        return;
    }
    func_00AC18(&D_0012D230, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_000301B4)
        D_00030198 = 5;
    if (D_00030198 != 0) {
        D_00030198--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_00030190) {
    case 0:
        break;
    case 2:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            D_000301A8 = 2;
            func_0145C8(0);
            func_0145C8(7);
        }
        break;
    case 1:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x4000) {
            D_000301A8 = 1;
            func_0145C8(1);
        }
        break;
    case 3:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 2;
        } else if (buttons & 0x8000) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 1;
        }
        break;
    case 6:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 2;
        } else if (buttons & 0x4000) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 1;
        }
        break;
    case 5:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 2;
        } else if (buttons & 0x2000) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 1;
        }
        break;
    case 4:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x8000) {
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 3;
        } else if (buttons & 0x2000) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 4;
        }
        break;
    default:
        D_000301A8 = 0;
        break;
    }
}
