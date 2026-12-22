/* RAC5 role
 * Symbol: func_0D6520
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
 * Evidence: func_0D6B18 closes the window and clears the same words,
 *   func_0AE3D8 sets the panel bit of the record in D_0021ED08, and
 *   func_0B5E08 plays a global sound by index. D_0021ECD8 is the display mode
 *   used by the drawing function of this window, and D_0021ECF0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D6520; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D6520 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0021ECD4;
extern int D_0021ECD8;
extern int D_0021ECE0;
extern int D_0021ECF0;
extern int D_0021ECF4;
extern unsigned char D_0021ECFC;
extern int D_0021ED00;
extern Prompt D_0021ED08[];
extern DrawObject D_00347F40;

extern int func_130FC0(int unused);
extern void func_0D6B18(int);
extern void func_0A5E00(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0AE3D8(unsigned int, int);
extern int func_0B5E08(int index);

void func_0D6520(int buttons)
{
    int busy = func_130FC0(1);
    unsigned int i;

    if (D_0021ECF4 != 0) {
        D_0021ECF4--;
        return;
    }
    D_0021ECF0 = 0;
    if (D_0021ECD4 == 0)
        return;
    if (--D_0021ECD4 == 0) {
        func_0D6B18(0);
        return;
    }
    func_0A5E00(&D_00347F40, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0021ECFC)
        D_0021ECE0 = 5;
    if (D_0021ECE0 != 0) {
        D_0021ECE0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0021ECD8) {
    case 0:
        break;
    case 2:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x1000) {
            D_0021ECF0 = 2;
            func_0B5E08(0);
            func_0B5E08(7);
        }
        break;
    case 1:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x4000) {
            D_0021ECF0 = 1;
            func_0B5E08(1);
        }
        break;
    case 3:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x1000) {
            func_0B5E08(0);
            func_0B5E08(7);
            D_0021ECF0 = 2;
        } else if (buttons & 0x8000) {
            func_0B5E08(1);
            func_0B5E08(7);
            D_0021ECF0 = 1;
        }
        break;
    case 6:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x1000) {
            func_0B5E08(0);
            func_0B5E08(7);
            D_0021ECF0 = 2;
        } else if (buttons & 0x4000) {
            func_0B5E08(1);
            func_0B5E08(7);
            D_0021ECF0 = 1;
        }
        break;
    case 5:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x1000) {
            func_0B5E08(0);
            func_0B5E08(7);
            D_0021ECF0 = 2;
        } else if (buttons & 0x2000) {
            func_0B5E08(1);
            func_0B5E08(7);
            D_0021ECF0 = 1;
        }
        break;
    case 4:
        func_0AE3D8(D_0021ED08[D_0021ED00].panel, 1);
        if (buttons & 0x8000) {
            func_0B5E08(0);
            func_0B5E08(7);
            D_0021ECF0 = 3;
        } else if (buttons & 0x2000) {
            func_0B5E08(1);
            func_0B5E08(7);
            D_0021ECF0 = 4;
        }
        break;
    default:
        D_0021ECF0 = 0;
        break;
    }
}
