/* RAC5 role
 * Symbol: func_0B8FD0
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
 * Evidence: The body changes the fields of the settings record D_001C4C2C that
 *   func_0B9950 shows in the menu D_001CEF58, calls func_025598 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B8FD0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B8FD0 */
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

extern Settings *D_001C4C2C;
extern char D_001CD6B0[];
extern unsigned char D_001CE7E4;
extern unsigned int D_001CE7E8;
extern Menu D_001CEF58;
extern unsigned int D_001CF000;
extern unsigned short D_001CF004;
extern unsigned char D_001D73C9;
extern char D_002F4CA0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_0812C0(int mask);
extern int func_081268(int mask);
extern int func_0AF8B0(int sound);
extern void func_018E18(int state, int argument);
extern int func_0B6348(int mode);
extern void func_0B8FC0(void);
extern void func_025598(void);
extern int func_0B2F38(Menu *menu, unsigned int pressed);
extern char *func_127FB0(int key);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(unsigned int level);
extern unsigned int func_0D03B0(void);
extern void func_0D0688(int keep);
extern unsigned int func_0AC330(const void *blend);
extern void func_0B9950(void);
extern void func_025640(void);
extern void func_025320(void);

void func_0B8FD0(void)
{
    int confirm = 0;
    unsigned int pressed = func_0812C0(0x6B10);
    unsigned int held = func_081268(0x6B10);
    int first_volume = D_001C4C2C->volumes[0];
    int second_volume = D_001C4C2C->volumes[1];
    int changed;

    if (D_001CF000 == 0) {
        if (pressed & 8) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            func_018E18(4, 0);
        } else if (pressed & 0x1000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            func_0B6348(6);
        } else if (pressed & 0x4000) {
            D_001CE7E4 = 1;
            changed = 1;
            switch (D_001CEF58.selected) {
            case 0:
                D_001C4C2C->subtitles = 1 - D_001C4C2C->subtitles;
                break;
            case 3:
                D_001C4C2C->help_text = 1 - D_001C4C2C->help_text;
                break;
            case 4:
                D_001C4C2C->help_voice = 1 - D_001C4C2C->help_voice;
                break;
            case 5:
                D_001C4C2C->widescreen = 1 - D_001C4C2C->widescreen;
                break;
            case 6:
                func_0B8FC0();
                break;
            case 7:
                D_001C4C2C->mode = (D_001C4C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0AF8B0(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001CE7E4 = 1;
            switch (D_001CEF58.selected) {
            case 0:
                D_001C4C2C->subtitles = 1 - D_001C4C2C->subtitles;
                break;
            case 3:
                D_001C4C2C->help_text = 1 - D_001C4C2C->help_text;
                break;
            case 4:
                D_001C4C2C->help_voice = 1 - D_001C4C2C->help_voice;
                break;
            case 5:
                D_001C4C2C->widescreen = 1 - D_001C4C2C->widescreen;
                break;
            case 6:
                func_0B8FC0();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001C4C2C->mode = (D_001C4C2C->mode + 2) % 3;
                else
                    D_001C4C2C->mode = (D_001C4C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0AF8B0(11);
        } else if (held & 0xA0) {
            D_001CF004++;
            D_001CE7E4 = 1;
            changed = 1;
            switch (D_001CEF58.selected) {
            case 1:
                if (held & 0x80)
                    D_001C4C2C->volumes[0] -= 5;
                else
                    D_001C4C2C->volumes[0] += 5;
                func_025598();
                break;
            case 2:
                if (held & 0x80)
                    D_001C4C2C->volumes[1] -= 5;
                else
                    D_001C4C2C->volumes[1] += 5;
                func_025598();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001CF004 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B2F38(&D_001CEF58, pressed);
        }
    } else {
        switch (D_001CF000) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001CF000 = 0;
            } else {
                func_0D08A8(3, func_127FB0(0x312), func_127FB0(0x30B), func_127FB0(0x218));
                func_0D08E0(10);
                D_001CF000++;
            }
            break;
        case 2:
            switch (func_0D03B0()) {
            case 2:
                D_001CF000 = 0;
                func_0D0688(0);
                break;
            case 1:
                D_001D73C9 = 1;
                D_001CE7E8 = 450;
                D_001CF000++;
                g_bProgressive = 1;
                break;
            default:
                func_0D08E0(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001CE7E8 / 30 + 1 > 1)
                sprintf(D_002F4CA0, func_127FB0(0x313), D_001CE7E8 / 30 + 1);
            else
                sprintf(D_002F4CA0, func_127FB0(0x32F), D_001CE7E8 / 30 + 1);
            func_0D08A8(5, D_002F4CA0, func_127FB0(0x217), func_127FB0(0x219));
            func_0D08E0(10);
            answer = func_0D03B0();
            if (answer == 1) {
                D_001D73C9 = 0;
                func_0D0688(0);
                D_001CF000 = 0;
                g_bProgressive = 1;
            } else {
                D_001CE7E8--;
                if (D_001CE7E8 == 0 || answer == 2) {
                    D_001D73C9 = 0;
                    func_0D0688(0);
                    D_001CF000 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001CEF58.color = func_0AC330(D_001CD6B0);
    func_0B9950();
    func_025640();
    if (confirm && (first_volume != D_001C4C2C->volumes[0] || second_volume != D_001C4C2C->volumes[1])) {
        func_0AF8B0(11);
        D_001CF004 = 0;
    }
    func_025320();
}
