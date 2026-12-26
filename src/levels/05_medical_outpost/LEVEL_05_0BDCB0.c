/* RAC5 role
 * Symbol: func_0BDCB0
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
 * Evidence: The body changes the fields of the settings record D_001E332C that
 *   func_0BE630 shows in the menu D_001ED658, calls func_026AA8 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BDCB0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BDCB0 */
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

extern Settings *D_001E332C;
extern char D_001EBDB0[];
extern unsigned char D_001ECEE4;
extern unsigned int D_001ECEE8;
extern Menu D_001ED658;
extern unsigned int D_001ED700;
extern unsigned short D_001ED704;
extern unsigned char D_001F5AC9;
extern char D_00314CA0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_085978(int mask);
extern int func_085920(int mask);
extern int func_0B45C8(int sound);
extern void func_019DC0(int state, int argument);
extern int func_0BB028(int mode);
extern void func_0BDCA0(void);
extern void func_026AA8(void);
extern int func_0B7C50(Menu *menu, unsigned int pressed);
extern char *func_12DE28(int key);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(unsigned int level);
extern unsigned int func_0D5000(void);
extern void func_0D52D8(int keep);
extern unsigned int func_0B1078(const void *blend);
extern void func_0BE630(void);
extern void func_026B50(void);
extern void func_026830(void);

void func_0BDCB0(void)
{
    int confirm = 0;
    unsigned int pressed = func_085978(0x6B10);
    unsigned int held = func_085920(0x6B10);
    int first_volume = D_001E332C->volumes[0];
    int second_volume = D_001E332C->volumes[1];
    int changed;

    if (D_001ED700 == 0) {
        if (pressed & 8) {
            func_0B45C8(0);
            func_0B45C8(7);
            func_019DC0(4, 0);
        } else if (pressed & 0x1000) {
            func_0B45C8(0);
            func_0B45C8(7);
            func_0BB028(6);
        } else if (pressed & 0x4000) {
            D_001ECEE4 = 1;
            changed = 1;
            switch (D_001ED658.selected) {
            case 0:
                D_001E332C->subtitles = 1 - D_001E332C->subtitles;
                break;
            case 3:
                D_001E332C->help_text = 1 - D_001E332C->help_text;
                break;
            case 4:
                D_001E332C->help_voice = 1 - D_001E332C->help_voice;
                break;
            case 5:
                D_001E332C->widescreen = 1 - D_001E332C->widescreen;
                break;
            case 6:
                func_0BDCA0();
                break;
            case 7:
                D_001E332C->mode = (D_001E332C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B45C8(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001ECEE4 = 1;
            switch (D_001ED658.selected) {
            case 0:
                D_001E332C->subtitles = 1 - D_001E332C->subtitles;
                break;
            case 3:
                D_001E332C->help_text = 1 - D_001E332C->help_text;
                break;
            case 4:
                D_001E332C->help_voice = 1 - D_001E332C->help_voice;
                break;
            case 5:
                D_001E332C->widescreen = 1 - D_001E332C->widescreen;
                break;
            case 6:
                func_0BDCA0();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001E332C->mode = (D_001E332C->mode + 2) % 3;
                else
                    D_001E332C->mode = (D_001E332C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B45C8(11);
        } else if (held & 0xA0) {
            D_001ED704++;
            D_001ECEE4 = 1;
            changed = 1;
            switch (D_001ED658.selected) {
            case 1:
                if (held & 0x80)
                    D_001E332C->volumes[0] -= 5;
                else
                    D_001E332C->volumes[0] += 5;
                func_026AA8();
                break;
            case 2:
                if (held & 0x80)
                    D_001E332C->volumes[1] -= 5;
                else
                    D_001E332C->volumes[1] += 5;
                func_026AA8();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001ED704 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B7C50(&D_001ED658, pressed);
        }
    } else {
        switch (D_001ED700) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001ED700 = 0;
            } else {
                func_0D54F8(3, func_12DE28(0x312), func_12DE28(0x30B), func_12DE28(0x218));
                func_0D5530(10);
                D_001ED700++;
            }
            break;
        case 2:
            switch (func_0D5000()) {
            case 2:
                D_001ED700 = 0;
                func_0D52D8(0);
                break;
            case 1:
                D_001F5AC9 = 1;
                D_001ECEE8 = 450;
                D_001ED700++;
                g_bProgressive = 1;
                break;
            default:
                func_0D5530(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001ECEE8 / 30 + 1 > 1)
                sprintf(D_00314CA0, func_12DE28(0x313), D_001ECEE8 / 30 + 1);
            else
                sprintf(D_00314CA0, func_12DE28(0x32F), D_001ECEE8 / 30 + 1);
            func_0D54F8(5, D_00314CA0, func_12DE28(0x217), func_12DE28(0x219));
            func_0D5530(10);
            answer = func_0D5000();
            if (answer == 1) {
                D_001F5AC9 = 0;
                func_0D52D8(0);
                D_001ED700 = 0;
                g_bProgressive = 1;
            } else {
                D_001ECEE8--;
                if (D_001ECEE8 == 0 || answer == 2) {
                    D_001F5AC9 = 0;
                    func_0D52D8(0);
                    D_001ED700 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001ED658.color = func_0B1078(D_001EBDB0);
    func_0BE630();
    func_026B50();
    if (confirm && (first_volume != D_001E332C->volumes[0] || second_volume != D_001E332C->volumes[1])) {
        func_0B45C8(11);
        D_001ED704 = 0;
    }
    func_026830();
}
