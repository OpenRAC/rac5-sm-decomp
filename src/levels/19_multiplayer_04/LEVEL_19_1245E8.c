/* RAC5 role
 * Symbol: func_1245E8
 * Name: UpdateMatchSettingsPage
 * Kind: inferred
 * Subsystem: Menus / Multiplayer settings
 * Confidence: medium
 * Behavior: Pad handling of a settings page. While a dialog is open it only
 *   draws the dialog and closes it when func_0C5A28 answers 2. Otherwise bits
 *   0x1000 and 0x8000 leave the page, bits 0x20 and 0x80 step the selected
 *   value up or down with wrap-around (0..6, twice 0..99, or the cursor of an
 *   eight-entry option grid), and on the grid bit 0x4000 toggles the option
 *   unless func_122520 reports it as locked. Everything else goes to the
 *   common menu input func_0A7FD0, and the page text is refreshed at the end.
 * Evidence: The option word at 0x1C is toggled by cursor position and
 *   func_122520 returns a bit mask that depends on the mode. That the page
 *   belongs to multiplayer match settings is inferred from the module and
 *   these values.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1245E8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1245E8 */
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

extern int D_002E2BC4;
extern Page D_001BE018;
extern unsigned int D_001BE0C0;
extern Settings D_001BD208;
extern char D_001ABC30[];

extern unsigned int func_079AA0(int mask);
extern char *func_10F9D0(int key);
extern void func_0C5F20(int kind, void *message, void *button, void *extra);
extern unsigned int func_0C5A28(void);
extern PageItem *func_0A8D30(void *page);
extern int func_0A4928(int sound);
extern int func_0AB7E0(int page);
extern int func_122520(Settings *settings);
extern int func_0A7FD0(Page *page, int pressed);
extern int func_0A0CB0(void *text);

void func_1245E8(void)
{
    unsigned int pressed = func_079AA0(0x6B10);

    if (D_002E2BC4 != 0) {
        if (D_002E2BC4 == 1) {
            char *message = func_10F9D0(0x9E6);
            char *button = func_10F9D0(0x218);

            func_0C5F20(2, message, button, 0);
            if (func_0C5A28() == 2)
                D_002E2BC4 = 0;
        }
    } else {
        PageItem *item = func_0A8D30(&D_001BE018);

        if (pressed & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            func_0AB7E0(0x2D);
            return;
        }
        if (pressed & 0x8000) {
            func_0AB7E0(0x32);
        } else if (pressed & 0x20) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A4928(11);
                    if (D_001BD208.mode == 6)
                        D_001BD208.mode = 0;
                    else
                        D_001BD208.mode++;
                    break;
                case 1:
                    func_0A4928(11);
                    if (D_001BD208.time == 99)
                        D_001BD208.time = 0;
                    else
                        D_001BD208.time++;
                    break;
                case 2:
                    func_0A4928(11);
                    if (D_001BD208.score == 99)
                        D_001BD208.score = 0;
                    else
                        D_001BD208.score++;
                    break;
                case 3:
                    func_0A4928(11);
                    if (D_001BE0C0 == 3)
                        D_001BE0C0 = 0;
                    else if (D_001BE0C0 == 7)
                        D_001BE0C0 = 4;
                    else
                        D_001BE0C0++;
                    break;
                }
            }
        } else if (pressed & 0x80) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A4928(11);
                    if (D_001BD208.mode == 0)
                        D_001BD208.mode = 6;
                    else
                        D_001BD208.mode--;
                    break;
                case 1:
                    func_0A4928(11);
                    if (D_001BD208.time == 0)
                        D_001BD208.time = 99;
                    else
                        D_001BD208.time--;
                    break;
                case 2:
                    func_0A4928(11);
                    if (D_001BD208.score == 0)
                        D_001BD208.score = 99;
                    else
                        D_001BD208.score--;
                    break;
                case 3:
                    func_0A4928(11);
                    if (D_001BE0C0 == 0)
                        D_001BE0C0 = 3;
                    else if (D_001BE0C0 == 4)
                        D_001BE0C0 = 7;
                    else
                        D_001BE0C0--;
                    break;
                }
            }
        } else if (item != 0 && item->command == 3) {
            if (pressed & 0x4000) {
                if ((func_122520(&D_001BD208) >> D_001BE0C0) & 1) {
                    func_0A4928(11);
                } else {
                    func_0A4928(1);
                    D_001BD208.options ^= 1 << D_001BE0C0;
                }
            } else if ((pressed & 0x10) && D_001BE0C0 >= 4) {
                func_0A4928(11);
                D_001BE0C0 -= 4;
            } else if ((pressed & 0x40) && D_001BE0C0 < 4) {
                func_0A4928(11);
                D_001BE0C0 += 4;
            } else {
                func_0A7FD0(&D_001BE018, pressed);
            }
        } else {
            func_0A7FD0(&D_001BE018, pressed);
        }
    }
    D_001BE018.text = func_0A0CB0(D_001ABC30);
}
