/* RAC5 role
 * Symbol: func_123C80
 * Name: UpdateMatchSettingsPage
 * Kind: inferred
 * Subsystem: Menus / Multiplayer settings
 * Confidence: medium
 * Behavior: Pad handling of a settings page. While a dialog is open it only
 *   draws the dialog and closes it when func_0C6150 answers 2. Otherwise bits
 *   0x1000 and 0x8000 leave the page, bits 0x20 and 0x80 step the selected
 *   value up or down with wrap-around (0..6, twice 0..99, or the cursor of an
 *   eight-entry option grid), and on the grid bit 0x4000 toggles the option
 *   unless func_121BB8 reports it as locked. Everything else goes to the
 *   common menu input func_0A86F8, and the page text is refreshed at the end.
 * Evidence: The option word at 0x1C is toggled by cursor position and
 *   func_121BB8 returns a bit mask that depends on the mode. That the page
 *   belongs to multiplayer match settings is inferred from the module and
 *   these values.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x123C80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x123C80 */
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

extern int D_002E2A44;
extern Page D_001BCEA0;
extern unsigned int D_001BCF48;
extern Settings D_001BC090;
extern char D_001AAAB0[];

extern unsigned int func_0795B8(int mask);
extern char *func_10F330(int key);
extern void func_0C6648(int kind, void *message, void *button, void *extra);
extern unsigned int func_0C6150(void);
extern PageItem *func_0A9458(void *page);
extern int func_0A50B0(int sound);
extern int func_0ABF08(int page);
extern int func_121BB8(Settings *settings);
extern int func_0A86F8(Page *page, int pressed);
extern int func_0A1420(void *text);

void func_123C80(void)
{
    unsigned int pressed = func_0795B8(0x6B10);

    if (D_002E2A44 != 0) {
        if (D_002E2A44 == 1) {
            char *message = func_10F330(0x9E6);
            char *button = func_10F330(0x218);

            func_0C6648(2, message, button, 0);
            if (func_0C6150() == 2)
                D_002E2A44 = 0;
        }
    } else {
        PageItem *item = func_0A9458(&D_001BCEA0);

        if (pressed & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            func_0ABF08(0x2D);
            return;
        }
        if (pressed & 0x8000) {
            func_0ABF08(0x32);
        } else if (pressed & 0x20) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A50B0(11);
                    if (D_001BC090.mode == 6)
                        D_001BC090.mode = 0;
                    else
                        D_001BC090.mode++;
                    break;
                case 1:
                    func_0A50B0(11);
                    if (D_001BC090.time == 99)
                        D_001BC090.time = 0;
                    else
                        D_001BC090.time++;
                    break;
                case 2:
                    func_0A50B0(11);
                    if (D_001BC090.score == 99)
                        D_001BC090.score = 0;
                    else
                        D_001BC090.score++;
                    break;
                case 3:
                    func_0A50B0(11);
                    if (D_001BCF48 == 3)
                        D_001BCF48 = 0;
                    else if (D_001BCF48 == 7)
                        D_001BCF48 = 4;
                    else
                        D_001BCF48++;
                    break;
                }
            }
        } else if (pressed & 0x80) {
            if (item != 0) {
                switch (item->command) {
                case 0:
                    func_0A50B0(11);
                    if (D_001BC090.mode == 0)
                        D_001BC090.mode = 6;
                    else
                        D_001BC090.mode--;
                    break;
                case 1:
                    func_0A50B0(11);
                    if (D_001BC090.time == 0)
                        D_001BC090.time = 99;
                    else
                        D_001BC090.time--;
                    break;
                case 2:
                    func_0A50B0(11);
                    if (D_001BC090.score == 0)
                        D_001BC090.score = 99;
                    else
                        D_001BC090.score--;
                    break;
                case 3:
                    func_0A50B0(11);
                    if (D_001BCF48 == 0)
                        D_001BCF48 = 3;
                    else if (D_001BCF48 == 4)
                        D_001BCF48 = 7;
                    else
                        D_001BCF48--;
                    break;
                }
            }
        } else if (item != 0 && item->command == 3) {
            if (pressed & 0x4000) {
                if ((func_121BB8(&D_001BC090) >> D_001BCF48) & 1) {
                    func_0A50B0(11);
                } else {
                    func_0A50B0(1);
                    D_001BC090.options ^= 1 << D_001BCF48;
                }
            } else if ((pressed & 0x10) && D_001BCF48 >= 4) {
                func_0A50B0(11);
                D_001BCF48 -= 4;
            } else if ((pressed & 0x40) && D_001BCF48 < 4) {
                func_0A50B0(11);
                D_001BCF48 += 4;
            } else {
                func_0A86F8(&D_001BCEA0, pressed);
            }
        } else {
            func_0A86F8(&D_001BCEA0, pressed);
        }
    }
    D_001BCEA0.text = func_0A1420(D_001AAAB0);
}
