/* RAC5 role
 * Symbol: func_0C6018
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
 * Evidence: The body changes the fields of the settings record D_00208C2C that
 *   func_0C6998 shows in the menu D_00213298, calls func_028450 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C6018; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C6018 */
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

extern Settings *D_00208C2C;
extern char D_002119F0[];
extern unsigned char D_00212B24;
extern unsigned int D_00212B28;
extern Menu D_00213298;
extern unsigned int D_00213340;
extern unsigned short D_00213344;
extern unsigned char D_0021B709;
extern char D_003402E0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_08E950(int mask);
extern int func_08E8F8(int mask);
extern int func_0BC930(int sound);
extern void func_01B188(int state, int argument);
extern int func_0C3390(int mode);
extern void func_0C6008(void);
extern void func_028450(void);
extern int func_0BFFB8(Menu *menu, unsigned int pressed);
extern char *func_138860(int key);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(unsigned int level);
extern unsigned int func_0DD3E8(void);
extern void func_0DD6C0(int keep);
extern unsigned int func_0B93C8(const void *blend);
extern void func_0C6998(void);
extern void func_0284F8(void);
extern void func_0281D8(void);

void func_0C6018(void)
{
    int confirm = 0;
    unsigned int pressed = func_08E950(0x6B10);
    unsigned int held = func_08E8F8(0x6B10);
    int first_volume = D_00208C2C->volumes[0];
    int second_volume = D_00208C2C->volumes[1];
    int changed;

    if (D_00213340 == 0) {
        if (pressed & 8) {
            func_0BC930(0);
            func_0BC930(7);
            func_01B188(4, 0);
        } else if (pressed & 0x1000) {
            func_0BC930(0);
            func_0BC930(7);
            func_0C3390(6);
        } else if (pressed & 0x4000) {
            D_00212B24 = 1;
            changed = 1;
            switch (D_00213298.selected) {
            case 0:
                D_00208C2C->subtitles = 1 - D_00208C2C->subtitles;
                break;
            case 3:
                D_00208C2C->help_text = 1 - D_00208C2C->help_text;
                break;
            case 4:
                D_00208C2C->help_voice = 1 - D_00208C2C->help_voice;
                break;
            case 5:
                D_00208C2C->widescreen = 1 - D_00208C2C->widescreen;
                break;
            case 6:
                func_0C6008();
                break;
            case 7:
                D_00208C2C->mode = (D_00208C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0BC930(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_00212B24 = 1;
            switch (D_00213298.selected) {
            case 0:
                D_00208C2C->subtitles = 1 - D_00208C2C->subtitles;
                break;
            case 3:
                D_00208C2C->help_text = 1 - D_00208C2C->help_text;
                break;
            case 4:
                D_00208C2C->help_voice = 1 - D_00208C2C->help_voice;
                break;
            case 5:
                D_00208C2C->widescreen = 1 - D_00208C2C->widescreen;
                break;
            case 6:
                func_0C6008();
                break;
            case 7:
                if (pressed & 0x80)
                    D_00208C2C->mode = (D_00208C2C->mode + 2) % 3;
                else
                    D_00208C2C->mode = (D_00208C2C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0BC930(11);
        } else if (held & 0xA0) {
            D_00213344++;
            D_00212B24 = 1;
            changed = 1;
            switch (D_00213298.selected) {
            case 1:
                if (held & 0x80)
                    D_00208C2C->volumes[0] -= 5;
                else
                    D_00208C2C->volumes[0] += 5;
                func_028450();
                break;
            case 2:
                if (held & 0x80)
                    D_00208C2C->volumes[1] -= 5;
                else
                    D_00208C2C->volumes[1] += 5;
                func_028450();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00213344 >= 8.000159f)
                confirm = 1;
        } else {
            func_0BFFB8(&D_00213298, pressed);
        }
    } else {
        switch (D_00213340) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00213340 = 0;
            } else {
                func_0DD8E0(3, func_138860(0x312), func_138860(0x30B), func_138860(0x218));
                func_0DD918(10);
                D_00213340++;
            }
            break;
        case 2:
            switch (func_0DD3E8()) {
            case 2:
                D_00213340 = 0;
                func_0DD6C0(0);
                break;
            case 1:
                D_0021B709 = 1;
                D_00212B28 = 450;
                D_00213340++;
                g_bProgressive = 1;
                break;
            default:
                func_0DD918(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_00212B28 / 30 + 1 > 1)
                sprintf(D_003402E0, func_138860(0x313), D_00212B28 / 30 + 1);
            else
                sprintf(D_003402E0, func_138860(0x32F), D_00212B28 / 30 + 1);
            func_0DD8E0(5, D_003402E0, func_138860(0x217), func_138860(0x219));
            func_0DD918(10);
            answer = func_0DD3E8();
            if (answer == 1) {
                D_0021B709 = 0;
                func_0DD6C0(0);
                D_00213340 = 0;
                g_bProgressive = 1;
            } else {
                D_00212B28--;
                if (D_00212B28 == 0 || answer == 2) {
                    D_0021B709 = 0;
                    func_0DD6C0(0);
                    D_00213340 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_00213298.color = func_0B93C8(D_002119F0);
    func_0C6998();
    func_0284F8();
    if (confirm && (first_volume != D_00208C2C->volumes[0] || second_volume != D_00208C2C->volumes[1])) {
        func_0BC930(11);
        D_00213344 = 0;
    }
    func_0281D8();
}
