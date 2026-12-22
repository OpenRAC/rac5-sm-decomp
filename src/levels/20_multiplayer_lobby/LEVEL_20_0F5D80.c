/* RAC5 role
 * Symbol: func_0F5D80
 * Name: UpdateMatchSettingsPage
 * Kind: inferred
 * Subsystem: Menus / Multiplayer settings
 * Confidence: medium
 * Behavior: Pad handling of a settings page. While a dialog is open it only
 *   draws the dialog and closes it when func_0B0680 answers 2. Otherwise bits
 *   0x1000 and 0x8000 leave the page, bits 0x20 and 0x80 step the selected
 *   value up or down with wrap-around (0..6, twice 0..99, or the cursor of an
 *   eight-entry option grid), and on the grid bit 0x4000 toggles the option
 *   unless func_0F3CB8 reports it as locked. Everything else goes to the
 *   common menu input func_092C28, and the page text is refreshed at the end.
 * Evidence: The option word at 0x1C is toggled by cursor position and
 *   func_0F3CB8 returns a bit mask that depends on the mode. That the page
 *   belongs to multiplayer match settings is inferred from the module and
 *   these values.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F5D80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F5D80 */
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

extern int D_00205F84;
extern Page D_0011F540;
extern unsigned int D_0011F5E8;
extern Settings D_0011E730;
extern char D_0010D190[];

extern unsigned int func_067228(int mask);
extern char *func_0E2118(int key);
extern void func_0B0B78(int kind, void *message, void *button, void *extra);
extern unsigned int func_0B0680(void);
extern PageItem *func_093988(void *page);
extern int func_08F6B0(int sound);
extern int func_096438(int page);
extern int func_0F3CB8(Settings *settings);
extern int func_092C28(Page *page, int pressed);
extern int func_08BB18(void *text);

void func_0F5D80(void)
{
    unsigned int pressed = func_067228(0x6B10);

    if (D_00205F84 != 0) {
        if (D_00205F84 == 1) {
            char *message = func_0E2118(0x9E6);
            char *button = func_0E2118(0x218);

            func_0B0B78(2, message, button, 0);
            if (func_0B0680() == 2)
                D_00205F84 = 0;
        }
    } else {
        PageItem *item = func_093988(&D_0011F540);

        if (pressed & 0x1000) {
            func_08F6B0(0);
            func_08F6B0(7);
            func_096438(0x2D);
            return;
        }
        if (pressed & 0x8000) {
            func_096438(0x32);
        } else if (pressed & 0x20) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_08F6B0(11);
                    if (D_0011E730.mode == 6)
                        D_0011E730.mode = 0;
                    else
                        D_0011E730.mode++;
                    break;
                case 1:
                    func_08F6B0(11);
                    if (D_0011E730.time == 99)
                        D_0011E730.time = 0;
                    else
                        D_0011E730.time++;
                    break;
                case 2:
                    func_08F6B0(11);
                    if (D_0011E730.score == 99)
                        D_0011E730.score = 0;
                    else
                        D_0011E730.score++;
                    break;
                case 3:
                    func_08F6B0(11);
                    if (D_0011F5E8 == 3)
                        D_0011F5E8 = 0;
                    else if (D_0011F5E8 == 7)
                        D_0011F5E8 = 4;
                    else
                        D_0011F5E8++;
                    break;
                }
            }
        } else if (pressed & 0x80) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_08F6B0(11);
                    if (D_0011E730.mode == 0)
                        D_0011E730.mode = 6;
                    else
                        D_0011E730.mode--;
                    break;
                case 1:
                    func_08F6B0(11);
                    if (D_0011E730.time == 0)
                        D_0011E730.time = 99;
                    else
                        D_0011E730.time--;
                    break;
                case 2:
                    func_08F6B0(11);
                    if (D_0011E730.score == 0)
                        D_0011E730.score = 99;
                    else
                        D_0011E730.score--;
                    break;
                case 3:
                    func_08F6B0(11);
                    if (D_0011F5E8 == 0)
                        D_0011F5E8 = 3;
                    else if (D_0011F5E8 == 4)
                        D_0011F5E8 = 7;
                    else
                        D_0011F5E8--;
                    break;
                }
            }
        } else if (item != 0 && item->command == 3) {
            if (pressed & 0x4000) {
                if ((func_0F3CB8(&D_0011E730) >> D_0011F5E8) & 1) {
                    func_08F6B0(11);
                } else {
                    func_08F6B0(1);
                    D_0011E730.options ^= 1 << D_0011F5E8;
                }
            } else if ((pressed & 0x10) && D_0011F5E8 >= 4) {
                func_08F6B0(11);
                D_0011F5E8 -= 4;
            } else if ((pressed & 0x40) && D_0011F5E8 < 4) {
                func_08F6B0(11);
                D_0011F5E8 += 4;
            } else {
                func_092C28(&D_0011F540, pressed);
            }
        } else {
            func_092C28(&D_0011F540, pressed);
        }
    }
    D_0011F540.text = func_08BB18(D_0010D190);
}
