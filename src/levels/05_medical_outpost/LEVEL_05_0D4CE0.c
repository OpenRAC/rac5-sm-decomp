/* RAC5 role
 * Symbol: func_0D4CE0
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
 * Evidence: func_0D52D8 closes the window and clears the same words,
 *   func_0ACC18 sets the panel bit of the record in D_001F5A08, and
 *   func_0B45C8 plays a global sound by index. D_001F59D8 is the display mode
 *   used by the drawing function of this window, and D_001F59F0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D4CE0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D4CE0 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001F59D4;
extern int D_001F59D8;
extern int D_001F59E0;
extern int D_001F59F0;
extern int D_001F59F4;
extern unsigned char D_001F59FC;
extern int D_001F5A00;
extern Prompt D_001F5A08[];
extern DrawObject D_00318F80;

extern int func_12E570(int unused);
extern void func_0D52D8(int);
extern void func_0A4640(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0ACC18(unsigned int, int);
extern int func_0B45C8(int index);

void func_0D4CE0(int buttons)
{
    int busy = func_12E570(1);
    unsigned int i;

    if (D_001F59F4 != 0) {
        D_001F59F4--;
        return;
    }
    D_001F59F0 = 0;
    if (D_001F59D4 == 0)
        return;
    if (--D_001F59D4 == 0) {
        func_0D52D8(0);
        return;
    }
    func_0A4640(&D_00318F80, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001F59FC)
        D_001F59E0 = 5;
    if (D_001F59E0 != 0) {
        D_001F59E0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001F59D8) {
    case 0:
        break;
    case 2:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x1000) {
            D_001F59F0 = 2;
            func_0B45C8(0);
            func_0B45C8(7);
        }
        break;
    case 1:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x4000) {
            D_001F59F0 = 1;
            func_0B45C8(1);
        }
        break;
    case 3:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x1000) {
            func_0B45C8(0);
            func_0B45C8(7);
            D_001F59F0 = 2;
        } else if (buttons & 0x8000) {
            func_0B45C8(1);
            func_0B45C8(7);
            D_001F59F0 = 1;
        }
        break;
    case 6:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x1000) {
            func_0B45C8(0);
            func_0B45C8(7);
            D_001F59F0 = 2;
        } else if (buttons & 0x4000) {
            func_0B45C8(1);
            func_0B45C8(7);
            D_001F59F0 = 1;
        }
        break;
    case 5:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x1000) {
            func_0B45C8(0);
            func_0B45C8(7);
            D_001F59F0 = 2;
        } else if (buttons & 0x2000) {
            func_0B45C8(1);
            func_0B45C8(7);
            D_001F59F0 = 1;
        }
        break;
    case 4:
        func_0ACC18(D_001F5A08[D_001F5A00].panel, 1);
        if (buttons & 0x8000) {
            func_0B45C8(0);
            func_0B45C8(7);
            D_001F59F0 = 3;
        } else if (buttons & 0x2000) {
            func_0B45C8(1);
            func_0B45C8(7);
            D_001F59F0 = 4;
        }
        break;
    default:
        D_001F59F0 = 0;
        break;
    }
}
