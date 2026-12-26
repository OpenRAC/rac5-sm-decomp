/* RAC5 role
 * Symbol: func_0BF4F0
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
 * Evidence: The body changes the fields of the settings record D_0020C62C that
 *   func_0BFE70 shows in the menu D_00216958, calls func_027B48 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BF4F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BF4F0 */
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

extern Settings *D_0020C62C;
extern char D_002150B0[];
extern unsigned char D_002161E4;
extern unsigned int D_002161E8;
extern Menu D_00216958;
extern unsigned int D_00216A00;
extern unsigned short D_00216A04;
extern unsigned char D_0021EDC9;
extern char D_00343C60[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_087E78(int mask);
extern int func_087E20(int mask);
extern int func_0B5E08(int sound);
extern void func_01A590(int state, int argument);
extern int func_0BC868(int mode);
extern void func_0BF4E0(void);
extern void func_027B48(void);
extern int func_0B9490(Menu *menu, unsigned int pressed);
extern char *func_130878(int key);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(unsigned int level);
extern unsigned int func_0D6840(void);
extern void func_0D6B18(int keep);
extern unsigned int func_0B28A0(const void *blend);
extern void func_0BFE70(void);
extern void func_027BF0(void);
extern void func_0278D0(void);

void func_0BF4F0(void)
{
    int confirm = 0;
    unsigned int pressed = func_087E78(0x6B10);
    unsigned int held = func_087E20(0x6B10);
    int first_volume = D_0020C62C->volumes[0];
    int second_volume = D_0020C62C->volumes[1];
    int changed;

    if (D_00216A00 == 0) {
        if (pressed & 8) {
            func_0B5E08(0);
            func_0B5E08(7);
            func_01A590(4, 0);
        } else if (pressed & 0x1000) {
            func_0B5E08(0);
            func_0B5E08(7);
            func_0BC868(6);
        } else if (pressed & 0x4000) {
            D_002161E4 = 1;
            changed = 1;
            switch (D_00216958.selected) {
            case 0:
                D_0020C62C->subtitles = 1 - D_0020C62C->subtitles;
                break;
            case 3:
                D_0020C62C->help_text = 1 - D_0020C62C->help_text;
                break;
            case 4:
                D_0020C62C->help_voice = 1 - D_0020C62C->help_voice;
                break;
            case 5:
                D_0020C62C->widescreen = 1 - D_0020C62C->widescreen;
                break;
            case 6:
                func_0BF4E0();
                break;
            case 7:
                D_0020C62C->mode = (D_0020C62C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B5E08(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_002161E4 = 1;
            switch (D_00216958.selected) {
            case 0:
                D_0020C62C->subtitles = 1 - D_0020C62C->subtitles;
                break;
            case 3:
                D_0020C62C->help_text = 1 - D_0020C62C->help_text;
                break;
            case 4:
                D_0020C62C->help_voice = 1 - D_0020C62C->help_voice;
                break;
            case 5:
                D_0020C62C->widescreen = 1 - D_0020C62C->widescreen;
                break;
            case 6:
                func_0BF4E0();
                break;
            case 7:
                if (pressed & 0x80)
                    D_0020C62C->mode = (D_0020C62C->mode + 2) % 3;
                else
                    D_0020C62C->mode = (D_0020C62C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B5E08(11);
        } else if (held & 0xA0) {
            D_00216A04++;
            D_002161E4 = 1;
            changed = 1;
            switch (D_00216958.selected) {
            case 1:
                if (held & 0x80)
                    D_0020C62C->volumes[0] -= 5;
                else
                    D_0020C62C->volumes[0] += 5;
                func_027B48();
                break;
            case 2:
                if (held & 0x80)
                    D_0020C62C->volumes[1] -= 5;
                else
                    D_0020C62C->volumes[1] += 5;
                func_027B48();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00216A04 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B9490(&D_00216958, pressed);
        }
    } else {
        switch (D_00216A00) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00216A00 = 0;
            } else {
                func_0D6D38(3, func_130878(0x312), func_130878(0x30B), func_130878(0x218));
                func_0D6D70(10);
                D_00216A00++;
            }
            break;
        case 2:
            switch (func_0D6840()) {
            case 2:
                D_00216A00 = 0;
                func_0D6B18(0);
                break;
            case 1:
                D_0021EDC9 = 1;
                D_002161E8 = 450;
                D_00216A00++;
                g_bProgressive = 1;
                break;
            default:
                func_0D6D70(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_002161E8 / 30 + 1 > 1)
                sprintf(D_00343C60, func_130878(0x313), D_002161E8 / 30 + 1);
            else
                sprintf(D_00343C60, func_130878(0x32F), D_002161E8 / 30 + 1);
            func_0D6D38(5, D_00343C60, func_130878(0x217), func_130878(0x219));
            func_0D6D70(10);
            answer = func_0D6840();
            if (answer == 1) {
                D_0021EDC9 = 0;
                func_0D6B18(0);
                D_00216A00 = 0;
                g_bProgressive = 1;
            } else {
                D_002161E8--;
                if (D_002161E8 == 0 || answer == 2) {
                    D_0021EDC9 = 0;
                    func_0D6B18(0);
                    D_00216A00 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_00216958.color = func_0B28A0(D_002150B0);
    func_0BFE70();
    func_027BF0();
    if (confirm && (first_volume != D_0020C62C->volumes[0] || second_volume != D_0020C62C->volumes[1])) {
        func_0B5E08(11);
        D_00216A04 = 0;
    }
    func_0278D0();
}
