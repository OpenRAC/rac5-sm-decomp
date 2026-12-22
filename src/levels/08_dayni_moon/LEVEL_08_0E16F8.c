/* RAC5 role
 * Symbol: func_0E16F8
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
 * Evidence: func_0E1CF0 closes the window and clears the same words,
 *   func_0B8F90 sets the panel bit of the record in D_0024F548, and
 *   func_0C0F10 plays a global sound by index. D_0024F518 is the display mode
 *   used by the drawing function of this window, and D_0024F530 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E16F8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E16F8 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0024F514;
extern int D_0024F518;
extern int D_0024F520;
extern int D_0024F530;
extern int D_0024F534;
extern unsigned char D_0024F53C;
extern int D_0024F540;
extern Prompt D_0024F548[];
extern DrawObject D_0037C340;

extern int func_144130(int unused);
extern void func_0E1CF0(int);
extern void func_0B0978(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0B8F90(unsigned int, int);
extern int func_0C0F10(int index);

void func_0E16F8(int buttons)
{
    int busy = func_144130(1);
    unsigned int i;

    if (D_0024F534 != 0) {
        D_0024F534--;
        return;
    }
    D_0024F530 = 0;
    if (D_0024F514 == 0)
        return;
    if (--D_0024F514 == 0) {
        func_0E1CF0(0);
        return;
    }
    func_0B0978(&D_0037C340, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0024F53C)
        D_0024F520 = 5;
    if (D_0024F520 != 0) {
        D_0024F520--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0024F518) {
    case 0:
        break;
    case 2:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x1000) {
            D_0024F530 = 2;
            func_0C0F10(0);
            func_0C0F10(7);
        }
        break;
    case 1:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x4000) {
            D_0024F530 = 1;
            func_0C0F10(1);
        }
        break;
    case 3:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x1000) {
            func_0C0F10(0);
            func_0C0F10(7);
            D_0024F530 = 2;
        } else if (buttons & 0x8000) {
            func_0C0F10(1);
            func_0C0F10(7);
            D_0024F530 = 1;
        }
        break;
    case 6:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x1000) {
            func_0C0F10(0);
            func_0C0F10(7);
            D_0024F530 = 2;
        } else if (buttons & 0x4000) {
            func_0C0F10(1);
            func_0C0F10(7);
            D_0024F530 = 1;
        }
        break;
    case 5:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x1000) {
            func_0C0F10(0);
            func_0C0F10(7);
            D_0024F530 = 2;
        } else if (buttons & 0x2000) {
            func_0C0F10(1);
            func_0C0F10(7);
            D_0024F530 = 1;
        }
        break;
    case 4:
        func_0B8F90(D_0024F548[D_0024F540].panel, 1);
        if (buttons & 0x8000) {
            func_0C0F10(0);
            func_0C0F10(7);
            D_0024F530 = 3;
        } else if (buttons & 0x2000) {
            func_0C0F10(1);
            func_0C0F10(7);
            D_0024F530 = 4;
        }
        break;
    default:
        D_0024F530 = 0;
        break;
    }
}
