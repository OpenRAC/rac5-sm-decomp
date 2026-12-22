/* RAC5 role
 * Symbol: func_0D8798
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
 * Evidence: func_0D8D90 closes the window and clears the same words,
 *   func_0B0658 sets the panel bit of the record in D_0021A988, and
 *   func_0B8080 plays a global sound by index. D_0021A958 is the display mode
 *   used by the drawing function of this window, and D_0021A970 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D8798; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D8798 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0021A954;
extern int D_0021A958;
extern int D_0021A960;
extern int D_0021A970;
extern int D_0021A974;
extern unsigned char D_0021A97C;
extern int D_0021A980;
extern Prompt D_0021A988[];
extern DrawObject D_003429C0;

extern int func_135BF8(int unused);
extern void func_0D8D90(int);
extern void func_0A8080(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0B0658(unsigned int, int);
extern int func_0B8080(int index);

void func_0D8798(int buttons)
{
    int busy = func_135BF8(1);
    unsigned int i;

    if (D_0021A974 != 0) {
        D_0021A974--;
        return;
    }
    D_0021A970 = 0;
    if (D_0021A954 == 0)
        return;
    if (--D_0021A954 == 0) {
        func_0D8D90(0);
        return;
    }
    func_0A8080(&D_003429C0, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_0021A97C)
        D_0021A960 = 5;
    if (D_0021A960 != 0) {
        D_0021A960--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_0021A958) {
    case 0:
        break;
    case 2:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x1000) {
            D_0021A970 = 2;
            func_0B8080(0);
            func_0B8080(7);
        }
        break;
    case 1:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x4000) {
            D_0021A970 = 1;
            func_0B8080(1);
        }
        break;
    case 3:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x1000) {
            func_0B8080(0);
            func_0B8080(7);
            D_0021A970 = 2;
        } else if (buttons & 0x8000) {
            func_0B8080(1);
            func_0B8080(7);
            D_0021A970 = 1;
        }
        break;
    case 6:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x1000) {
            func_0B8080(0);
            func_0B8080(7);
            D_0021A970 = 2;
        } else if (buttons & 0x4000) {
            func_0B8080(1);
            func_0B8080(7);
            D_0021A970 = 1;
        }
        break;
    case 5:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x1000) {
            func_0B8080(0);
            func_0B8080(7);
            D_0021A970 = 2;
        } else if (buttons & 0x2000) {
            func_0B8080(1);
            func_0B8080(7);
            D_0021A970 = 1;
        }
        break;
    case 4:
        func_0B0658(D_0021A988[D_0021A980].panel, 1);
        if (buttons & 0x8000) {
            func_0B8080(0);
            func_0B8080(7);
            D_0021A970 = 3;
        } else if (buttons & 0x2000) {
            func_0B8080(1);
            func_0B8080(7);
            D_0021A970 = 4;
        }
        break;
    default:
        D_0021A970 = 0;
        break;
    }
}
