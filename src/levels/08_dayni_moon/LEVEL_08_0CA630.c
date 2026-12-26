/* RAC5 role
 * Symbol: func_0CA630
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
 * Evidence: The body changes the fields of the settings record D_0023CB2C that
 *   func_0CAFB0 shows in the menu D_00247198, calls func_028290 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CA630; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CA630 */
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

extern Settings *D_0023CB2C;
extern char D_002458F0[];
extern unsigned char D_00246A24;
extern unsigned int D_00246A28;
extern Menu D_00247198;
extern unsigned int D_00247240;
extern unsigned short D_00247244;
extern unsigned char D_0024F609;
extern char D_00378060[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_090070(int mask);
extern int func_090018(int mask);
extern int func_0C0F10(int sound);
extern void func_01B1A0(int state, int argument);
extern int func_0C79A8(int mode);
extern void func_0CA620(void);
extern void func_028290(void);
extern int func_0C4598(Menu *menu, unsigned int pressed);
extern char *func_1439E8(int key);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(unsigned int level);
extern unsigned int func_0E1A18(void);
extern void func_0E1CF0(int keep);
extern unsigned int func_0BD750(const void *blend);
extern void func_0CAFB0(void);
extern void func_028338(void);
extern void func_028018(void);

void func_0CA630(void)
{
    int confirm = 0;
    unsigned int pressed = func_090070(0x6B10);
    unsigned int held = func_090018(0x6B10);
    int first_volume = D_0023CB2C->volumes[0];
    int second_volume = D_0023CB2C->volumes[1];
    int changed;

    if (D_00247240 == 0) {
        if (pressed & 8) {
            func_0C0F10(0);
            func_0C0F10(7);
            func_01B1A0(4, 0);
        } else if (pressed & 0x1000) {
            func_0C0F10(0);
            func_0C0F10(7);
            func_0C79A8(6);
        } else if (pressed & 0x4000) {
            D_00246A24 = 1;
            changed = 1;
            switch (D_00247198.selected) {
            case 0:
                D_0023CB2C->subtitles = 1 - D_0023CB2C->subtitles;
                break;
            case 3:
                D_0023CB2C->help_text = 1 - D_0023CB2C->help_text;
                break;
            case 4:
                D_0023CB2C->help_voice = 1 - D_0023CB2C->help_voice;
                break;
            case 5:
                D_0023CB2C->widescreen = 1 - D_0023CB2C->widescreen;
                break;
            case 6:
                func_0CA620();
                break;
            case 7:
                D_0023CB2C->mode = (D_0023CB2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0C0F10(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_00246A24 = 1;
            switch (D_00247198.selected) {
            case 0:
                D_0023CB2C->subtitles = 1 - D_0023CB2C->subtitles;
                break;
            case 3:
                D_0023CB2C->help_text = 1 - D_0023CB2C->help_text;
                break;
            case 4:
                D_0023CB2C->help_voice = 1 - D_0023CB2C->help_voice;
                break;
            case 5:
                D_0023CB2C->widescreen = 1 - D_0023CB2C->widescreen;
                break;
            case 6:
                func_0CA620();
                break;
            case 7:
                if (pressed & 0x80)
                    D_0023CB2C->mode = (D_0023CB2C->mode + 2) % 3;
                else
                    D_0023CB2C->mode = (D_0023CB2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0C0F10(11);
        } else if (held & 0xA0) {
            D_00247244++;
            D_00246A24 = 1;
            changed = 1;
            switch (D_00247198.selected) {
            case 1:
                if (held & 0x80)
                    D_0023CB2C->volumes[0] -= 5;
                else
                    D_0023CB2C->volumes[0] += 5;
                func_028290();
                break;
            case 2:
                if (held & 0x80)
                    D_0023CB2C->volumes[1] -= 5;
                else
                    D_0023CB2C->volumes[1] += 5;
                func_028290();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00247244 >= 8.000159f)
                confirm = 1;
        } else {
            func_0C4598(&D_00247198, pressed);
        }
    } else {
        switch (D_00247240) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00247240 = 0;
            } else {
                func_0E1F10(3, func_1439E8(0x312), func_1439E8(0x30B), func_1439E8(0x218));
                func_0E1F48(10);
                D_00247240++;
            }
            break;
        case 2:
            switch (func_0E1A18()) {
            case 2:
                D_00247240 = 0;
                func_0E1CF0(0);
                break;
            case 1:
                D_0024F609 = 1;
                D_00246A28 = 450;
                D_00247240++;
                g_bProgressive = 1;
                break;
            default:
                func_0E1F48(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_00246A28 / 30 + 1 > 1)
                sprintf(D_00378060, func_1439E8(0x313), D_00246A28 / 30 + 1);
            else
                sprintf(D_00378060, func_1439E8(0x32F), D_00246A28 / 30 + 1);
            func_0E1F10(5, D_00378060, func_1439E8(0x217), func_1439E8(0x219));
            func_0E1F48(10);
            answer = func_0E1A18();
            if (answer == 1) {
                D_0024F609 = 0;
                func_0E1CF0(0);
                D_00247240 = 0;
                g_bProgressive = 1;
            } else {
                D_00246A28--;
                if (D_00246A28 == 0 || answer == 2) {
                    D_0024F609 = 0;
                    func_0E1CF0(0);
                    D_00247240 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_00247198.color = func_0BD750(D_002458F0);
    func_0CAFB0();
    func_028338();
    if (confirm && (first_volume != D_0023CB2C->volumes[0] || second_volume != D_0023CB2C->volumes[1])) {
        func_0C0F10(11);
        D_00247244 = 0;
    }
    func_028018();
}
