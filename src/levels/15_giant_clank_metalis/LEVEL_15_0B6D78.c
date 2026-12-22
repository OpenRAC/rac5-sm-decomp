/* RAC5 role
 * Symbol: func_0B6D78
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
 * Evidence: func_0B7370 closes the window and clears the same words,
 *   func_08EF20 sets the panel bit of the record in D_0015B308, and
 *   func_096530 plays a global sound by index. D_0015B2D8 is the display mode
 *   used by the drawing function of this window, and D_0015B2F0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B6D78, LEVEL_21.REL + 0x0B6D78; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B6D78 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0015B2D4;
extern int D_0015B2D8;
extern int D_0015B2E0;
extern int D_0015B2F0;
extern int D_0015B2F4;
extern unsigned char D_0015B2FC;
extern int D_0015B300;
extern Prompt D_0015B308[];
extern DrawObject D_00244900;

extern int func_0F1AC0(int unused);
extern void func_0B7370(int);
extern void func_086948(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_08EF20(unsigned int, int);
extern int func_096530(int index);

void func_0B6D78(int buttons)
{
    int busy = func_0F1AC0(1);
    unsigned int i;

    if (D_0015B2F4 != 0) {
        D_0015B2F4--;
        return;
    }
    D_0015B2F0 = 0;
    if (D_0015B2D4 == 0)
        return;
    if (--D_0015B2D4 == 0) {
        func_0B7370(0);
        return;
    }
    func_086948(&D_00244900, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0015B2FC)
        D_0015B2E0 = 5;
    if (D_0015B2E0 != 0) {
        D_0015B2E0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0015B2D8) {
    case 0:
        break;
    case 2:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x1000) {
            D_0015B2F0 = 2;
            func_096530(0);
            func_096530(7);
        }
        break;
    case 1:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x4000) {
            D_0015B2F0 = 1;
            func_096530(1);
        }
        break;
    case 3:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x1000) {
            func_096530(0);
            func_096530(7);
            D_0015B2F0 = 2;
        } else if (buttons & 0x8000) {
            func_096530(1);
            func_096530(7);
            D_0015B2F0 = 1;
        }
        break;
    case 6:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x1000) {
            func_096530(0);
            func_096530(7);
            D_0015B2F0 = 2;
        } else if (buttons & 0x4000) {
            func_096530(1);
            func_096530(7);
            D_0015B2F0 = 1;
        }
        break;
    case 5:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x1000) {
            func_096530(0);
            func_096530(7);
            D_0015B2F0 = 2;
        } else if (buttons & 0x2000) {
            func_096530(1);
            func_096530(7);
            D_0015B2F0 = 1;
        }
        break;
    case 4:
        func_08EF20(D_0015B308[D_0015B300].panel, 1);
        if (buttons & 0x8000) {
            func_096530(0);
            func_096530(7);
            D_0015B2F0 = 3;
        } else if (buttons & 0x2000) {
            func_096530(1);
            func_096530(7);
            D_0015B2F0 = 4;
        }
        break;
    default:
        D_0015B2F0 = 0;
        break;
    }
}
