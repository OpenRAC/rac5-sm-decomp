/* RAC5 role
 * Symbol: func_09FD50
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
 * Evidence: The body changes the fields of the settings record D_00148C2C that
 *   func_0A06D0 shows in the menu D_00152F58, calls func_021C18 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09FD50, LEVEL_21.REL + 0x09FD50; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09FD50 */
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

extern Settings *D_00148C2C;
extern char D_001516B0[];
extern unsigned char D_001527E4;
extern unsigned int D_001527E8;
extern Menu D_00152F58;
extern unsigned int D_00153000;
extern unsigned short D_00153004;
extern unsigned char D_0015B3C9;
extern char D_00240620[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_06C700(int mask);
extern int func_06C6A8(int mask);
extern int func_096530(int sound);
extern void func_016A10(int state, int argument);
extern int func_09D0C8(int mode);
extern void func_09FD40(void);
extern void func_021C18(void);
extern int func_099CF0(Menu *menu, unsigned int pressed);
extern char *func_0F1378(int key);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(unsigned int level);
extern unsigned int func_0B7098(void);
extern void func_0B7370(int keep);
extern unsigned int func_093380(const void *blend);
extern void func_0A06D0(void);
extern void func_021CC0(void);
extern void func_0219A0(void);

void func_09FD50(void)
{
    int confirm = 0;
    unsigned int pressed = func_06C700(0x6B10);
    unsigned int held = func_06C6A8(0x6B10);
    int first_volume = D_00148C2C->volumes[0];
    int second_volume = D_00148C2C->volumes[1];
    int changed;

    if (D_00153000 == 0) {
        if (pressed & 8) {
            func_096530(0);
            func_096530(7);
            func_016A10(4, 0);
        } else if (pressed & 0x1000) {
            func_096530(0);
            func_096530(7);
            func_09D0C8(6);
        } else if (pressed & 0x4000) {
            D_001527E4 = 1;
            changed = 1;
            switch (D_00152F58.selected) {
            case 0:
                D_00148C2C->subtitles = 1 - D_00148C2C->subtitles;
                break;
            case 3:
                D_00148C2C->help_text = 1 - D_00148C2C->help_text;
                break;
            case 4:
                D_00148C2C->help_voice = 1 - D_00148C2C->help_voice;
                break;
            case 5:
                D_00148C2C->widescreen = 1 - D_00148C2C->widescreen;
                break;
            case 6:
                func_09FD40();
                break;
            case 7:
                D_00148C2C->mode = (D_00148C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_096530(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001527E4 = 1;
            switch (D_00152F58.selected) {
            case 0:
                D_00148C2C->subtitles = 1 - D_00148C2C->subtitles;
                break;
            case 3:
                D_00148C2C->help_text = 1 - D_00148C2C->help_text;
                break;
            case 4:
                D_00148C2C->help_voice = 1 - D_00148C2C->help_voice;
                break;
            case 5:
                D_00148C2C->widescreen = 1 - D_00148C2C->widescreen;
                break;
            case 6:
                func_09FD40();
                break;
            case 7:
                if (pressed & 0x80)
                    D_00148C2C->mode = (D_00148C2C->mode + 2) % 3;
                else
                    D_00148C2C->mode = (D_00148C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_096530(11);
        } else if (held & 0xA0) {
            D_00153004++;
            D_001527E4 = 1;
            changed = 1;
            switch (D_00152F58.selected) {
            case 1:
                if (held & 0x80)
                    D_00148C2C->volumes[0] -= 5;
                else
                    D_00148C2C->volumes[0] += 5;
                func_021C18();
                break;
            case 2:
                if (held & 0x80)
                    D_00148C2C->volumes[1] -= 5;
                else
                    D_00148C2C->volumes[1] += 5;
                func_021C18();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00153004 >= 8.000159f)
                confirm = 1;
        } else {
            func_099CF0(&D_00152F58, pressed);
        }
    } else {
        switch (D_00153000) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00153000 = 0;
            } else {
                func_0B7590(3, func_0F1378(0x312), func_0F1378(0x30B), func_0F1378(0x218));
                func_0B75C8(10);
                D_00153000++;
            }
            break;
        case 2:
            switch (func_0B7098()) {
            case 2:
                D_00153000 = 0;
                func_0B7370(0);
                break;
            case 1:
                D_0015B3C9 = 1;
                D_001527E8 = 450;
                D_00153000++;
                g_bProgressive = 1;
                break;
            default:
                func_0B75C8(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001527E8 / 30 + 1 > 1)
                sprintf(D_00240620, func_0F1378(0x313), D_001527E8 / 30 + 1);
            else
                sprintf(D_00240620, func_0F1378(0x32F), D_001527E8 / 30 + 1);
            func_0B7590(5, D_00240620, func_0F1378(0x217), func_0F1378(0x219));
            func_0B75C8(10);
            answer = func_0B7098();
            if (answer == 1) {
                D_0015B3C9 = 0;
                func_0B7370(0);
                D_00153000 = 0;
                g_bProgressive = 1;
            } else {
                D_001527E8--;
                if (D_001527E8 == 0 || answer == 2) {
                    D_0015B3C9 = 0;
                    func_0B7370(0);
                    D_00153000 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_00152F58.color = func_093380(D_001516B0);
    func_0A06D0();
    func_021CC0();
    if (confirm && (first_volume != D_00148C2C->volumes[0] || second_volume != D_00148C2C->volumes[1])) {
        func_096530(11);
        D_00153004 = 0;
    }
    func_0219A0();
}
