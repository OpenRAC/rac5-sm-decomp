/* RAC5 role
 * Symbol: func_0BA008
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
 * Evidence: The body changes the fields of the settings record D_001E2EAC that
 *   func_0BA988 shows in the menu D_001ED1D8, calls func_026218 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BA008; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BA008 */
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

extern Settings *D_001E2EAC;
extern char D_001EB930[];
extern unsigned char D_001ECA64;
extern unsigned int D_001ECA68;
extern Menu D_001ED1D8;
extern unsigned int D_001ED280;
extern unsigned short D_001ED284;
extern unsigned char D_001F5649;
extern char D_00315B60[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_080E98(int mask);
extern int func_080E40(int mask);
extern int func_0B0848(int sound);
extern void func_019028(int state, int argument);
extern int func_0B7380(int mode);
extern void func_0B9FF8(void);
extern void func_026218(void);
extern int func_0B3FA8(Menu *menu, unsigned int pressed);
extern char *func_128B80(int key);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(unsigned int level);
extern unsigned int func_0D1358(void);
extern void func_0D1630(int keep);
extern unsigned int func_0AD2F8(const void *blend);
extern void func_0BA988(void);
extern void func_0262C0(void);
extern void func_025FA0(void);

void func_0BA008(void)
{
    int confirm = 0;
    unsigned int pressed = func_080E98(0x6B10);
    unsigned int held = func_080E40(0x6B10);
    int first_volume = D_001E2EAC->volumes[0];
    int second_volume = D_001E2EAC->volumes[1];
    int changed;

    if (D_001ED280 == 0) {
        if (pressed & 8) {
            func_0B0848(0);
            func_0B0848(7);
            func_019028(4, 0);
        } else if (pressed & 0x1000) {
            func_0B0848(0);
            func_0B0848(7);
            func_0B7380(6);
        } else if (pressed & 0x4000) {
            D_001ECA64 = 1;
            changed = 1;
            switch (D_001ED1D8.selected) {
            case 0:
                D_001E2EAC->subtitles = 1 - D_001E2EAC->subtitles;
                break;
            case 3:
                D_001E2EAC->help_text = 1 - D_001E2EAC->help_text;
                break;
            case 4:
                D_001E2EAC->help_voice = 1 - D_001E2EAC->help_voice;
                break;
            case 5:
                D_001E2EAC->widescreen = 1 - D_001E2EAC->widescreen;
                break;
            case 6:
                func_0B9FF8();
                break;
            case 7:
                D_001E2EAC->mode = (D_001E2EAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B0848(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001ECA64 = 1;
            switch (D_001ED1D8.selected) {
            case 0:
                D_001E2EAC->subtitles = 1 - D_001E2EAC->subtitles;
                break;
            case 3:
                D_001E2EAC->help_text = 1 - D_001E2EAC->help_text;
                break;
            case 4:
                D_001E2EAC->help_voice = 1 - D_001E2EAC->help_voice;
                break;
            case 5:
                D_001E2EAC->widescreen = 1 - D_001E2EAC->widescreen;
                break;
            case 6:
                func_0B9FF8();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001E2EAC->mode = (D_001E2EAC->mode + 2) % 3;
                else
                    D_001E2EAC->mode = (D_001E2EAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B0848(11);
        } else if (held & 0xA0) {
            D_001ED284++;
            D_001ECA64 = 1;
            changed = 1;
            switch (D_001ED1D8.selected) {
            case 1:
                if (held & 0x80)
                    D_001E2EAC->volumes[0] -= 5;
                else
                    D_001E2EAC->volumes[0] += 5;
                func_026218();
                break;
            case 2:
                if (held & 0x80)
                    D_001E2EAC->volumes[1] -= 5;
                else
                    D_001E2EAC->volumes[1] += 5;
                func_026218();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001ED284 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B3FA8(&D_001ED1D8, pressed);
        }
    } else {
        switch (D_001ED280) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001ED280 = 0;
            } else {
                func_0D1850(3, func_128B80(0x312), func_128B80(0x30B), func_128B80(0x218));
                func_0D1888(10);
                D_001ED280++;
            }
            break;
        case 2:
            switch (func_0D1358()) {
            case 2:
                D_001ED280 = 0;
                func_0D1630(0);
                break;
            case 1:
                D_001F5649 = 1;
                D_001ECA68 = 450;
                D_001ED280++;
                g_bProgressive = 1;
                break;
            default:
                func_0D1888(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001ECA68 / 30 + 1 > 1)
                sprintf(D_00315B60, func_128B80(0x313), D_001ECA68 / 30 + 1);
            else
                sprintf(D_00315B60, func_128B80(0x32F), D_001ECA68 / 30 + 1);
            func_0D1850(5, D_00315B60, func_128B80(0x217), func_128B80(0x219));
            func_0D1888(10);
            answer = func_0D1358();
            if (answer == 1) {
                D_001F5649 = 0;
                func_0D1630(0);
                D_001ED280 = 0;
                g_bProgressive = 1;
            } else {
                D_001ECA68--;
                if (D_001ECA68 == 0 || answer == 2) {
                    D_001F5649 = 0;
                    func_0D1630(0);
                    D_001ED280 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001ED1D8.color = func_0AD2F8(D_001EB930);
    func_0BA988();
    func_0262C0();
    if (confirm && (first_volume != D_001E2EAC->volumes[0] || second_volume != D_001E2EAC->volumes[1])) {
        func_0B0848(11);
        D_001ED284 = 0;
    }
    func_025FA0();
}
