/* RAC5 role
 * Symbol: func_0D0090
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
 * Evidence: func_0D0688 closes the window and clears the same words,
 *   func_0A7ED0 sets the panel bit of the record in D_001D7308, and
 *   func_0AF8B0 plays a global sound by index. D_001D72D8 is the display mode
 *   used by the drawing function of this window, and D_001D72F0 is returned by
 *   a getter. The names of the buttons and the meaning of the result numbers
 *   for the callers are not established here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D0090; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D0090 */
typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[8];
    unsigned int panel;
    char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_001D72D4;
extern int D_001D72D8;
extern int D_001D72E0;
extern int D_001D72F0;
extern int D_001D72F4;
extern unsigned char D_001D72FC;
extern int D_001D7300;
extern Prompt D_001D7308[];
extern DrawObject D_002F8F80;

extern int func_1286F8(int unused);
extern void func_0D0688(int);
extern void func_09F8F8(DrawObject *, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
extern int func_0A7ED0(unsigned int, int);
extern int func_0AF8B0(int index);

void func_0D0090(int buttons)
{
    int busy = func_1286F8(1);
    unsigned int i;

    if (D_001D72F4 != 0) {
        D_001D72F4--;
        return;
    }
    D_001D72F0 = 0;
    if (D_001D72D4 == 0)
        return;
    if (--D_001D72D4 == 0) {
        func_0D0688(0);
        return;
    }
    func_09F8F8(&D_002F8F80, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (busy && D_001D72FC)
        D_001D72E0 = 5;
    if (D_001D72E0 != 0) {
        D_001D72E0--;
        return;
    }
    for (i = 0; i < 3; i++) {
    }
    switch (D_001D72D8) {
    case 0:
        break;
    case 2:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x1000) {
            D_001D72F0 = 2;
            func_0AF8B0(0);
            func_0AF8B0(7);
        }
        break;
    case 1:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x4000) {
            D_001D72F0 = 1;
            func_0AF8B0(1);
        }
        break;
    case 3:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x1000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            D_001D72F0 = 2;
        } else if (buttons & 0x8000) {
            func_0AF8B0(1);
            func_0AF8B0(7);
            D_001D72F0 = 1;
        }
        break;
    case 6:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x1000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            D_001D72F0 = 2;
        } else if (buttons & 0x4000) {
            func_0AF8B0(1);
            func_0AF8B0(7);
            D_001D72F0 = 1;
        }
        break;
    case 5:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x1000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            D_001D72F0 = 2;
        } else if (buttons & 0x2000) {
            func_0AF8B0(1);
            func_0AF8B0(7);
            D_001D72F0 = 1;
        }
        break;
    case 4:
        func_0A7ED0(D_001D7308[D_001D7300].panel, 1);
        if (buttons & 0x8000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            D_001D72F0 = 3;
        } else if (buttons & 0x2000) {
            func_0AF8B0(1);
            func_0AF8B0(7);
            D_001D72F0 = 4;
        }
        break;
    default:
        D_001D72F0 = 0;
        break;
    }
}
