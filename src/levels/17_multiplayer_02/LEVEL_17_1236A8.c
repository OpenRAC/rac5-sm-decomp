/* RAC5 role
 * Symbol: func_1236A8
 * Name: UpdateMatchSettingsPage
 * Kind: inferred
 * Subsystem: Menus / Multiplayer settings
 * Confidence: medium
 * Behavior: Pad handling of a settings page. While a dialog is open it only
 *   draws the dialog and closes it when func_0C5690 answers 2. Otherwise bits
 *   0x1000 and 0x8000 leave the page, bits 0x20 and 0x80 step the selected
 *   value up or down with wrap-around (0..6, twice 0..99, or the cursor of an
 *   eight-entry option grid), and on the grid bit 0x4000 toggles the option
 *   unless func_1215E0 reports it as locked. Everything else goes to the
 *   common menu input func_0A7C38, and the page text is refreshed at the end.
 * Evidence: The option word at 0x1C is toggled by cursor position and
 *   func_1215E0 returns a bit mask that depends on the mode. That the page
 *   belongs to multiplayer match settings is inferred from the module and
 *   these values.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1236A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1236A8 */
typedef struct {
    char pad00[0xD0];
    unsigned int command;
} PageItem;

typedef struct {
    char pad00[0x1C];
    int text;
} Page;

typedef struct {
    char pad00[0xC];
    unsigned int mode;
    char pad10[4];
    unsigned int time;
    unsigned int score;
    unsigned int options;
} Settings;

extern int D_002D3D44;
extern Page D_001B0498;
extern unsigned int D_001B0540;
extern Settings D_001AF688;
extern char D_0019E0B0[];

extern unsigned int func_07A030(int mask);
extern char *func_10E8A8(int key);
extern void func_0C5B88(int kind, void *message, void *button, void *extra);
extern unsigned int func_0C5690(void);
extern PageItem *func_0A8998(void *page);
extern int func_0A4590(int sound);
extern int func_0AB448(int page);
extern int func_1215E0(Settings *settings);
extern int func_0A7C38(Page *page, int pressed);
extern int func_0A0918(void *text);

void func_1236A8(void)
{
    unsigned int pressed = func_07A030(0x6B10);

    if (D_002D3D44 != 0) {
        if (D_002D3D44 == 1) {
            char *message = func_10E8A8(0x9E6);
            char *button = func_10E8A8(0x218);

            func_0C5B88(2, message, button, 0);
            if (func_0C5690() == 2)
                D_002D3D44 = 0;
        }
    } else {
        PageItem *item = func_0A8998(&D_001B0498);

        if (pressed & 0x1000) {
            func_0A4590(0);
            func_0A4590(7);
            func_0AB448(0x2D);
            return;
        }
        if (pressed & 0x8000) {
            func_0AB448(0x32);
        } else if (pressed & 0x20) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A4590(11);
                    if (D_001AF688.mode == 6)
                        D_001AF688.mode = 0;
                    else
                        D_001AF688.mode++;
                    break;
                case 1:
                    func_0A4590(11);
                    if (D_001AF688.time == 99)
                        D_001AF688.time = 0;
                    else
                        D_001AF688.time++;
                    break;
                case 2:
                    func_0A4590(11);
                    if (D_001AF688.score == 99)
                        D_001AF688.score = 0;
                    else
                        D_001AF688.score++;
                    break;
                case 3:
                    func_0A4590(11);
                    if (D_001B0540 == 3)
                        D_001B0540 = 0;
                    else if (D_001B0540 == 7)
                        D_001B0540 = 4;
                    else
                        D_001B0540++;
                    break;
                }
            }
        } else if (pressed & 0x80) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A4590(11);
                    if (D_001AF688.mode == 0)
                        D_001AF688.mode = 6;
                    else
                        D_001AF688.mode--;
                    break;
                case 1:
                    func_0A4590(11);
                    if (D_001AF688.time == 0)
                        D_001AF688.time = 99;
                    else
                        D_001AF688.time--;
                    break;
                case 2:
                    func_0A4590(11);
                    if (D_001AF688.score == 0)
                        D_001AF688.score = 99;
                    else
                        D_001AF688.score--;
                    break;
                case 3:
                    func_0A4590(11);
                    if (D_001B0540 == 0)
                        D_001B0540 = 3;
                    else if (D_001B0540 == 4)
                        D_001B0540 = 7;
                    else
                        D_001B0540--;
                    break;
                }
            }
        } else if (item != 0 && item->command == 3) {
            if (pressed & 0x4000) {
                if ((func_1215E0(&D_001AF688) >> D_001B0540) & 1) {
                    func_0A4590(11);
                } else {
                    func_0A4590(1);
                    D_001AF688.options ^= 1 << D_001B0540;
                }
            } else if ((pressed & 0x10) && D_001B0540 >= 4) {
                func_0A4590(11);
                D_001B0540 -= 4;
            } else if ((pressed & 0x40) && D_001B0540 < 4) {
                func_0A4590(11);
                D_001B0540 += 4;
            } else {
                func_0A7C38(&D_001B0498, pressed);
            }
        } else {
            func_0A7C38(&D_001B0498, pressed);
        }
    }
    D_001B0498.text = func_0A0918(D_0019E0B0);
}
