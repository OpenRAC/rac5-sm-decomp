/* RAC5 role
 * Symbol: func_0ADBB8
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
 * Evidence: The body changes the fields of the settings record D_0015332C that
 *   func_0AE538 shows in the menu D_0015D658, calls func_0225F8 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0ADBB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0ADBB8 */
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

extern Settings *D_0015332C;
extern char D_0015BDB0[];
extern unsigned char D_0015CEE4;
extern unsigned int D_0015CEE8;
extern Menu D_0015D658;
extern unsigned int D_0015D700;
extern unsigned short D_0015D704;
extern unsigned char D_00165AC9;
extern char D_0027E9A0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_079438(int mask);
extern int func_0793E0(int mask);
extern int func_0A4570(int sound);
extern void func_016E40(int state, int argument);
extern int func_0AAF30(int mode);
extern void func_0ADBA8(void);
extern void func_0225F8(void);
extern int func_0A7B50(Menu *menu, unsigned int pressed);
extern char *func_109980(int key);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(unsigned int level);
extern unsigned int func_0C4F98(void);
extern void func_0C5270(int keep);
extern unsigned int func_0A1138(const void *blend);
extern void func_0AE538(void);
extern void func_0226A0(void);
extern void func_022380(void);

void func_0ADBB8(void)
{
    int confirm = 0;
    unsigned int pressed = func_079438(0x6B10);
    unsigned int held = func_0793E0(0x6B10);
    int first_volume = D_0015332C->volumes[0];
    int second_volume = D_0015332C->volumes[1];
    int changed;

    if (D_0015D700 == 0) {
        if (pressed & 8) {
            func_0A4570(0);
            func_0A4570(7);
            func_016E40(4, 0);
        } else if (pressed & 0x1000) {
            func_0A4570(0);
            func_0A4570(7);
            func_0AAF30(6);
        } else if (pressed & 0x4000) {
            D_0015CEE4 = 1;
            changed = 1;
            switch (D_0015D658.selected) {
            case 0:
                D_0015332C->subtitles = 1 - D_0015332C->subtitles;
                break;
            case 3:
                D_0015332C->help_text = 1 - D_0015332C->help_text;
                break;
            case 4:
                D_0015332C->help_voice = 1 - D_0015332C->help_voice;
                break;
            case 5:
                D_0015332C->widescreen = 1 - D_0015332C->widescreen;
                break;
            case 6:
                func_0ADBA8();
                break;
            case 7:
                D_0015332C->mode = (D_0015332C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A4570(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_0015CEE4 = 1;
            switch (D_0015D658.selected) {
            case 0:
                D_0015332C->subtitles = 1 - D_0015332C->subtitles;
                break;
            case 3:
                D_0015332C->help_text = 1 - D_0015332C->help_text;
                break;
            case 4:
                D_0015332C->help_voice = 1 - D_0015332C->help_voice;
                break;
            case 5:
                D_0015332C->widescreen = 1 - D_0015332C->widescreen;
                break;
            case 6:
                func_0ADBA8();
                break;
            case 7:
                if (pressed & 0x80)
                    D_0015332C->mode = (D_0015332C->mode + 2) % 3;
                else
                    D_0015332C->mode = (D_0015332C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A4570(11);
        } else if (held & 0xA0) {
            D_0015D704++;
            D_0015CEE4 = 1;
            changed = 1;
            switch (D_0015D658.selected) {
            case 1:
                if (held & 0x80)
                    D_0015332C->volumes[0] -= 5;
                else
                    D_0015332C->volumes[0] += 5;
                func_0225F8();
                break;
            case 2:
                if (held & 0x80)
                    D_0015332C->volumes[1] -= 5;
                else
                    D_0015332C->volumes[1] += 5;
                func_0225F8();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_0015D704 >= 8.000159f)
                confirm = 1;
        } else {
            func_0A7B50(&D_0015D658, pressed);
        }
    } else {
        switch (D_0015D700) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_0015D700 = 0;
            } else {
                func_0C5490(3, func_109980(0x312), func_109980(0x30B), func_109980(0x218));
                func_0C54C8(10);
                D_0015D700++;
            }
            break;
        case 2:
            switch (func_0C4F98()) {
            case 2:
                D_0015D700 = 0;
                func_0C5270(0);
                break;
            case 1:
                D_00165AC9 = 1;
                D_0015CEE8 = 450;
                D_0015D700++;
                g_bProgressive = 1;
                break;
            default:
                func_0C54C8(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_0015CEE8 / 30 + 1 > 1)
                sprintf(D_0027E9A0, func_109980(0x313), D_0015CEE8 / 30 + 1);
            else
                sprintf(D_0027E9A0, func_109980(0x32F), D_0015CEE8 / 30 + 1);
            func_0C5490(5, D_0027E9A0, func_109980(0x217), func_109980(0x219));
            func_0C54C8(10);
            answer = func_0C4F98();
            if (answer == 1) {
                D_00165AC9 = 0;
                func_0C5270(0);
                D_0015D700 = 0;
                g_bProgressive = 1;
            } else {
                D_0015CEE8--;
                if (D_0015CEE8 == 0 || answer == 2) {
                    D_00165AC9 = 0;
                    func_0C5270(0);
                    D_0015D700 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_0015D658.color = func_0A1138(D_0015BDB0);
    func_0AE538();
    func_0226A0();
    if (confirm && (first_volume != D_0015332C->volumes[0] || second_volume != D_0015332C->volumes[1])) {
        func_0A4570(11);
        D_0015D704 = 0;
    }
    func_022380();
}
