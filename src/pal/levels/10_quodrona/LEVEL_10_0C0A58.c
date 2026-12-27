/* RAC5 role
 * Symbol: func_0C0A58
 * Name: UpdateOptionsMenu
 * Kind: descriptive
 * Subsystem: HUD and menus / Options menu
 * Confidence: medium
 * Behavior: Per-frame update of the options menu. Without an open dialog it
 *   leaves the menu, moves the selection or changes the selected setting with
 *   the pad: toggles, a choice of three modes, and two volume values that
 *   change by five per frame while a direction is held. Otherwise it runs the
 *   steps of the progressive scan dialog, which asks first, switches the mode
 *   on, and switches it off again when a countdown of 450 frames ends or the
 *   player refuses.
 * Evidence: The body changes the fields of the settings record D_001FCFAC that
 *   func_0C13D8 shows in the menu D_002072D8, calls func_027548 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C1730
 */

/* LEVEL_10.REL:0x0C1730 */
typedef struct {
    int pad_00[3];
    int subtitles;
    int help_text;
    int help_voice;
    int volumes[2];
    int widescreen;
    int pad_24[11];
    unsigned int mode;
} Settings;

typedef struct {
    int pad_00[2];
    int selected;
    int pad_0C[4];
    unsigned int color;
} Menu;

extern Settings *D_001FCFAC;
extern char D_00205A30[];
extern unsigned char D_00206B64;
extern unsigned int D_00206B68;
extern Menu D_002072D8;
extern unsigned int D_00207380;
extern unsigned short D_00207384;
extern unsigned char D_0020F749;
extern char D_003321E0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_088388(int mask);
extern int func_088330(int mask);
extern int func_0B71F8(int sound);
extern void func_019EA8(int state, int argument);
extern int func_0BDDD0(int mode);
extern void func_027548(void);
extern int func_0BA9F0(Menu *menu, unsigned int pressed);
extern char *func_130310(int key);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(unsigned int level);
extern unsigned int func_0D7E98(void);
extern void func_0D8170(int keep);
extern unsigned int func_0B3C90(const void *blend);
extern void func_0C13D8(void);
extern void func_0275F0(void);
extern void func_0272D0(void);

void func_0C0A58(void)
{
    int confirm = 0;
    unsigned int pressed = func_088388(0x6B10);
    unsigned int held = func_088330(0x6B10);
    int first_volume = D_001FCFAC->volumes[0];
    int second_volume = D_001FCFAC->volumes[1];
    int changed;
    int volumeChanged;

    if (D_00207380 == 0) {
        if (pressed & 8) {
            func_0B71F8(0);
            func_0B71F8(7);
            func_019EA8(4, 0);
        } else if (pressed & 0x1000) {
            func_0B71F8(0);
            func_0B71F8(7);
            func_0BDDD0(6);
        } else if (pressed & 0x4000) {
            D_00206B64 = 1;
            changed = 1;
            switch (D_002072D8.selected) {
            case 0:
                D_001FCFAC->subtitles = 1 - D_001FCFAC->subtitles;
                break;
            case 3:
                D_001FCFAC->help_text = 1 - D_001FCFAC->help_text;
                break;
            case 4:
                D_001FCFAC->help_voice = 1 - D_001FCFAC->help_voice;
                break;
            case 5:
                D_001FCFAC->widescreen = 1 - D_001FCFAC->widescreen;
                break;
            case 6:
                D_001FCFAC->mode = (D_001FCFAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B71F8(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_00206B64 = 1;
            switch (D_002072D8.selected) {
            case 0:
                D_001FCFAC->subtitles = 1 - D_001FCFAC->subtitles;
                break;
            case 3:
                D_001FCFAC->help_text = 1 - D_001FCFAC->help_text;
                break;
            case 4:
                D_001FCFAC->help_voice = 1 - D_001FCFAC->help_voice;
                break;
            case 5:
                D_001FCFAC->widescreen = 1 - D_001FCFAC->widescreen;
                break;
            case 6:
                if (pressed & 0x80)
                    D_001FCFAC->mode = (D_001FCFAC->mode + 2) % 3;
                else
                    D_001FCFAC->mode = (D_001FCFAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B71F8(11);
        } else if (held & 0xA0) {
            D_00207384++;
            D_00206B64 = 1;
            volumeChanged = 1;
            switch (D_002072D8.selected) {
            case 1:
                if (held & 0x80)
                    D_001FCFAC->volumes[0] -= 5;
                else
                    D_001FCFAC->volumes[0] += 5;
                func_027548();
                break;
            case 2:
                if (held & 0x80)
                    D_001FCFAC->volumes[1] -= 5;
                else
                    D_001FCFAC->volumes[1] += 5;
                func_027548();
                break;
            default:
                volumeChanged = 0;
                break;
            }
            if (volumeChanged && D_00207384 >= 6.6667995f)
                confirm = 1;
        } else {
            func_0BA9F0(&D_002072D8, pressed);
        }
    } else {
        switch (D_00207380) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00207380 = 0;
            } else {
                func_0D8390(3, func_130310(0x1743), func_130310(0x173C), func_130310(0x1649));
                func_0D83C8(10);
                D_00207380++;
            }
            break;
        case 2:
            switch (func_0D7E98()) {
            case 2:
                D_00207380 = 0;
                func_0D8170(0);
                break;
            case 1:
                D_0020F749 = 1;
                D_00206B68 = 375;
                D_00207380++;
                g_bProgressive = 1;
                break;
            default:
                func_0D83C8(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_00206B68 / 25 + 1 > 1)
                sprintf(D_003321E0, func_130310(0x1744), D_00206B68 / 25 + 1);
            else
                sprintf(D_003321E0, func_130310(0x1760), D_00206B68 / 25 + 1);
            func_0D8390(5, D_003321E0, func_130310(0x1648), func_130310(0x164A));
            func_0D83C8(10);
            answer = func_0D7E98();
            if (answer == 1) {
                D_0020F749 = 0;
                func_0D8170(0);
                D_00207380 = 0;
                g_bProgressive = 1;
            } else {
                D_00206B68--;
                if (D_00206B68 == 0 || answer == 2) {
                    D_0020F749 = 0;
                    func_0D8170(0);
                    D_00207380 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_002072D8.color = func_0B3C90(D_00205A30);
    func_0C13D8();
    func_0275F0();
    if (confirm && (first_volume != D_001FCFAC->volumes[0] || second_volume != D_001FCFAC->volumes[1])) {
        func_0B71F8(11);
        D_00207384 = 0;
    }
    func_0272D0();
}
