/* RAC5 role
 * Symbol: func_0BC9B8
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
 * Evidence: The body changes the fields of the settings record D_001DDDAC that
 *   func_0BD338 shows in the menu D_001E80D8, calls func_026C70 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BC9B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BC9B8 */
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

extern Settings *D_001DDDAC;
extern char D_001E6830[];
extern unsigned char D_001E7964;
extern unsigned int D_001E7968;
extern Menu D_001E80D8;
extern unsigned int D_001E8180;
extern unsigned short D_001E8184;
extern unsigned char D_001F0549;
extern char D_00310560[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_0849D8(int mask);
extern int func_084980(int mask);
extern int func_0B32D0(int sound);
extern void func_019C18(int state, int argument);
extern int func_0B9D30(int mode);
extern void func_0BC9A8(void);
extern void func_026C70(void);
extern int func_0B6958(Menu *menu, unsigned int pressed);
extern char *func_12B448(int key);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(unsigned int level);
extern unsigned int func_0D3D08(void);
extern void func_0D3FE0(int keep);
extern unsigned int func_0AFD68(const void *blend);
extern void func_0BD338(void);
extern void func_026D18(void);
extern void func_0269F8(void);

void func_0BC9B8(void)
{
    int confirm = 0;
    unsigned int pressed = func_0849D8(0x6B10);
    unsigned int held = func_084980(0x6B10);
    int first_volume = D_001DDDAC->volumes[0];
    int second_volume = D_001DDDAC->volumes[1];
    int changed;

    if (D_001E8180 == 0) {
        if (pressed & 8) {
            func_0B32D0(0);
            func_0B32D0(7);
            func_019C18(4, 0);
        } else if (pressed & 0x1000) {
            func_0B32D0(0);
            func_0B32D0(7);
            func_0B9D30(6);
        } else if (pressed & 0x4000) {
            D_001E7964 = 1;
            changed = 1;
            switch (D_001E80D8.selected) {
            case 0:
                D_001DDDAC->subtitles = 1 - D_001DDDAC->subtitles;
                break;
            case 3:
                D_001DDDAC->help_text = 1 - D_001DDDAC->help_text;
                break;
            case 4:
                D_001DDDAC->help_voice = 1 - D_001DDDAC->help_voice;
                break;
            case 5:
                D_001DDDAC->widescreen = 1 - D_001DDDAC->widescreen;
                break;
            case 6:
                func_0BC9A8();
                break;
            case 7:
                D_001DDDAC->mode = (D_001DDDAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B32D0(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001E7964 = 1;
            switch (D_001E80D8.selected) {
            case 0:
                D_001DDDAC->subtitles = 1 - D_001DDDAC->subtitles;
                break;
            case 3:
                D_001DDDAC->help_text = 1 - D_001DDDAC->help_text;
                break;
            case 4:
                D_001DDDAC->help_voice = 1 - D_001DDDAC->help_voice;
                break;
            case 5:
                D_001DDDAC->widescreen = 1 - D_001DDDAC->widescreen;
                break;
            case 6:
                func_0BC9A8();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001DDDAC->mode = (D_001DDDAC->mode + 2) % 3;
                else
                    D_001DDDAC->mode = (D_001DDDAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B32D0(11);
        } else if (held & 0xA0) {
            D_001E8184++;
            D_001E7964 = 1;
            changed = 1;
            switch (D_001E80D8.selected) {
            case 1:
                if (held & 0x80)
                    D_001DDDAC->volumes[0] -= 5;
                else
                    D_001DDDAC->volumes[0] += 5;
                func_026C70();
                break;
            case 2:
                if (held & 0x80)
                    D_001DDDAC->volumes[1] -= 5;
                else
                    D_001DDDAC->volumes[1] += 5;
                func_026C70();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001E8184 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B6958(&D_001E80D8, pressed);
        }
    } else {
        switch (D_001E8180) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001E8180 = 0;
            } else {
                func_0D4200(3, func_12B448(0x312), func_12B448(0x30B), func_12B448(0x218));
                func_0D4238(10);
                D_001E8180++;
            }
            break;
        case 2:
            switch (func_0D3D08()) {
            case 2:
                D_001E8180 = 0;
                func_0D3FE0(0);
                break;
            case 1:
                D_001F0549 = 1;
                D_001E7968 = 450;
                D_001E8180++;
                g_bProgressive = 1;
                break;
            default:
                func_0D4238(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001E7968 / 30 + 1 > 1)
                sprintf(D_00310560, func_12B448(0x313), D_001E7968 / 30 + 1);
            else
                sprintf(D_00310560, func_12B448(0x32F), D_001E7968 / 30 + 1);
            func_0D4200(5, D_00310560, func_12B448(0x217), func_12B448(0x219));
            func_0D4238(10);
            answer = func_0D3D08();
            if (answer == 1) {
                D_001F0549 = 0;
                func_0D3FE0(0);
                D_001E8180 = 0;
                g_bProgressive = 1;
            } else {
                D_001E7968--;
                if (D_001E7968 == 0 || answer == 2) {
                    D_001F0549 = 0;
                    func_0D3FE0(0);
                    D_001E8180 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001E80D8.color = func_0AFD68(D_001E6830);
    func_0BD338();
    func_026D18();
    if (confirm && (first_volume != D_001DDDAC->volumes[0] || second_volume != D_001DDDAC->volumes[1])) {
        func_0B32D0(11);
        D_001E8184 = 0;
    }
    func_0269F8();
}
