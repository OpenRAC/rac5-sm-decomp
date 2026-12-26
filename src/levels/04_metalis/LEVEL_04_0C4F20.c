/* RAC5 role
 * Symbol: func_0C4F20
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
 * Evidence: The body changes the fields of the settings record D_0020D12C that
 *   func_0C58A0 shows in the menu D_00217798, calls func_0278F8 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C4F20; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C4F20 */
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

extern Settings *D_0020D12C;
extern char D_00215EF0[];
extern unsigned char D_00217024;
extern unsigned int D_00217028;
extern Menu D_00217798;
extern unsigned int D_00217840;
extern unsigned short D_00217844;
extern unsigned char D_0021FC09;
extern char D_003435E0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_08B2B8(int mask);
extern int func_08B260(int mask);
extern int func_0BB828(int sound);
extern void func_01A4A8(int state, int argument);
extern int func_0C2298(int mode);
extern void func_0C4F10(void);
extern void func_0278F8(void);
extern int func_0BEE88(Menu *menu, unsigned int pressed);
extern char *func_13E930(int key);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(unsigned int level);
extern unsigned int func_0DC308(void);
extern void func_0DC5E0(int keep);
extern unsigned int func_0B8068(const void *blend);
extern void func_0C58A0(void);
extern void func_0279A0(void);
extern void func_027680(void);

void func_0C4F20(void)
{
    int confirm = 0;
    unsigned int pressed = func_08B2B8(0x6B10);
    unsigned int held = func_08B260(0x6B10);
    int first_volume = D_0020D12C->volumes[0];
    int second_volume = D_0020D12C->volumes[1];
    int changed;

    if (D_00217840 == 0) {
        if (pressed & 8) {
            func_0BB828(0);
            func_0BB828(7);
            func_01A4A8(4, 0);
        } else if (pressed & 0x1000) {
            func_0BB828(0);
            func_0BB828(7);
            func_0C2298(6);
        } else if (pressed & 0x4000) {
            D_00217024 = 1;
            changed = 1;
            switch (D_00217798.selected) {
            case 0:
                D_0020D12C->subtitles = 1 - D_0020D12C->subtitles;
                break;
            case 3:
                D_0020D12C->help_text = 1 - D_0020D12C->help_text;
                break;
            case 4:
                D_0020D12C->help_voice = 1 - D_0020D12C->help_voice;
                break;
            case 5:
                D_0020D12C->widescreen = 1 - D_0020D12C->widescreen;
                break;
            case 6:
                func_0C4F10();
                break;
            case 7:
                D_0020D12C->mode = (D_0020D12C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0BB828(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_00217024 = 1;
            switch (D_00217798.selected) {
            case 0:
                D_0020D12C->subtitles = 1 - D_0020D12C->subtitles;
                break;
            case 3:
                D_0020D12C->help_text = 1 - D_0020D12C->help_text;
                break;
            case 4:
                D_0020D12C->help_voice = 1 - D_0020D12C->help_voice;
                break;
            case 5:
                D_0020D12C->widescreen = 1 - D_0020D12C->widescreen;
                break;
            case 6:
                func_0C4F10();
                break;
            case 7:
                if (pressed & 0x80)
                    D_0020D12C->mode = (D_0020D12C->mode + 2) % 3;
                else
                    D_0020D12C->mode = (D_0020D12C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0BB828(11);
        } else if (held & 0xA0) {
            D_00217844++;
            D_00217024 = 1;
            changed = 1;
            switch (D_00217798.selected) {
            case 1:
                if (held & 0x80)
                    D_0020D12C->volumes[0] -= 5;
                else
                    D_0020D12C->volumes[0] += 5;
                func_0278F8();
                break;
            case 2:
                if (held & 0x80)
                    D_0020D12C->volumes[1] -= 5;
                else
                    D_0020D12C->volumes[1] += 5;
                func_0278F8();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00217844 >= 8.000159f)
                confirm = 1;
        } else {
            func_0BEE88(&D_00217798, pressed);
        }
    } else {
        switch (D_00217840) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00217840 = 0;
            } else {
                func_0DC800(3, func_13E930(0x312), func_13E930(0x30B), func_13E930(0x218));
                func_0DC838(10);
                D_00217840++;
            }
            break;
        case 2:
            switch (func_0DC308()) {
            case 2:
                D_00217840 = 0;
                func_0DC5E0(0);
                break;
            case 1:
                D_0021FC09 = 1;
                D_00217028 = 450;
                D_00217840++;
                g_bProgressive = 1;
                break;
            default:
                func_0DC838(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_00217028 / 30 + 1 > 1)
                sprintf(D_003435E0, func_13E930(0x313), D_00217028 / 30 + 1);
            else
                sprintf(D_003435E0, func_13E930(0x32F), D_00217028 / 30 + 1);
            func_0DC800(5, D_003435E0, func_13E930(0x217), func_13E930(0x219));
            func_0DC838(10);
            answer = func_0DC308();
            if (answer == 1) {
                D_0021FC09 = 0;
                func_0DC5E0(0);
                D_00217840 = 0;
                g_bProgressive = 1;
            } else {
                D_00217028--;
                if (D_00217028 == 0 || answer == 2) {
                    D_0021FC09 = 0;
                    func_0DC5E0(0);
                    D_00217840 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_00217798.color = func_0B8068(D_00215EF0);
    func_0C58A0();
    func_0279A0();
    if (confirm && (first_volume != D_0020D12C->volumes[0] || second_volume != D_0020D12C->volumes[1])) {
        func_0BB828(11);
        D_00217844 = 0;
    }
    func_027680();
}
