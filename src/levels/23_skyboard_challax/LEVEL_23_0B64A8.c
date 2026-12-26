/* RAC5 role
 * Symbol: func_0B64A8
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
 * Evidence: The body changes the fields of the settings record D_001C73AC that
 *   func_0B6E28 shows in the menu D_001D16D8, calls func_0259C0 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B64A8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B64A8 */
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

extern Settings *D_001C73AC;
extern char D_001CFE30[];
extern unsigned char D_001D0F64;
extern unsigned int D_001D0F68;
extern Menu D_001D16D8;
extern unsigned int D_001D1780;
extern unsigned short D_001D1784;
extern unsigned char D_001D9B49;
extern char D_002FA220[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_07DEE0(int mask);
extern int func_07DE88(int mask);
extern int func_0ACDE8(int sound);
extern void func_019338(int state, int argument);
extern int func_0B3820(int mode);
extern void func_0B6498(void);
extern void func_0259C0(void);
extern int func_0B0440(Menu *menu, unsigned int pressed);
extern char *func_123C28(int key);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(unsigned int level);
extern unsigned int func_0CD888(void);
extern void func_0CDB60(int keep);
extern unsigned int func_0A9898(const void *blend);
extern void func_0B6E28(void);
extern void func_025A68(void);
extern void func_025748(void);

void func_0B64A8(void)
{
    int confirm = 0;
    unsigned int pressed = func_07DEE0(0x6B10);
    unsigned int held = func_07DE88(0x6B10);
    int first_volume = D_001C73AC->volumes[0];
    int second_volume = D_001C73AC->volumes[1];
    int changed;

    if (D_001D1780 == 0) {
        if (pressed & 8) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            func_019338(4, 0);
        } else if (pressed & 0x1000) {
            func_0ACDE8(0);
            func_0ACDE8(7);
            func_0B3820(6);
        } else if (pressed & 0x4000) {
            D_001D0F64 = 1;
            changed = 1;
            switch (D_001D16D8.selected) {
            case 0:
                D_001C73AC->subtitles = 1 - D_001C73AC->subtitles;
                break;
            case 3:
                D_001C73AC->help_text = 1 - D_001C73AC->help_text;
                break;
            case 4:
                D_001C73AC->help_voice = 1 - D_001C73AC->help_voice;
                break;
            case 5:
                D_001C73AC->widescreen = 1 - D_001C73AC->widescreen;
                break;
            case 6:
                func_0B6498();
                break;
            case 7:
                D_001C73AC->mode = (D_001C73AC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0ACDE8(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001D0F64 = 1;
            switch (D_001D16D8.selected) {
            case 0:
                D_001C73AC->subtitles = 1 - D_001C73AC->subtitles;
                break;
            case 3:
                D_001C73AC->help_text = 1 - D_001C73AC->help_text;
                break;
            case 4:
                D_001C73AC->help_voice = 1 - D_001C73AC->help_voice;
                break;
            case 5:
                D_001C73AC->widescreen = 1 - D_001C73AC->widescreen;
                break;
            case 6:
                func_0B6498();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001C73AC->mode = (D_001C73AC->mode + 2) % 3;
                else
                    D_001C73AC->mode = (D_001C73AC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0ACDE8(11);
        } else if (held & 0xA0) {
            D_001D1784++;
            D_001D0F64 = 1;
            changed = 1;
            switch (D_001D16D8.selected) {
            case 1:
                if (held & 0x80)
                    D_001C73AC->volumes[0] -= 5;
                else
                    D_001C73AC->volumes[0] += 5;
                func_0259C0();
                break;
            case 2:
                if (held & 0x80)
                    D_001C73AC->volumes[1] -= 5;
                else
                    D_001C73AC->volumes[1] += 5;
                func_0259C0();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001D1784 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B0440(&D_001D16D8, pressed);
        }
    } else {
        switch (D_001D1780) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001D1780 = 0;
            } else {
                func_0CDD80(3, func_123C28(0x312), func_123C28(0x30B), func_123C28(0x218));
                func_0CDDB8(10);
                D_001D1780++;
            }
            break;
        case 2:
            switch (func_0CD888()) {
            case 2:
                D_001D1780 = 0;
                func_0CDB60(0);
                break;
            case 1:
                D_001D9B49 = 1;
                D_001D0F68 = 450;
                D_001D1780++;
                g_bProgressive = 1;
                break;
            default:
                func_0CDDB8(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001D0F68 / 30 + 1 > 1)
                sprintf(D_002FA220, func_123C28(0x313), D_001D0F68 / 30 + 1);
            else
                sprintf(D_002FA220, func_123C28(0x32F), D_001D0F68 / 30 + 1);
            func_0CDD80(5, D_002FA220, func_123C28(0x217), func_123C28(0x219));
            func_0CDDB8(10);
            answer = func_0CD888();
            if (answer == 1) {
                D_001D9B49 = 0;
                func_0CDB60(0);
                D_001D1780 = 0;
                g_bProgressive = 1;
            } else {
                D_001D0F68--;
                if (D_001D0F68 == 0 || answer == 2) {
                    D_001D9B49 = 0;
                    func_0CDB60(0);
                    D_001D1780 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001D16D8.color = func_0A9898(D_001CFE30);
    func_0B6E28();
    func_025A68();
    if (confirm && (first_volume != D_001C73AC->volumes[0] || second_volume != D_001C73AC->volumes[1])) {
        func_0ACDE8(11);
        D_001D1784 = 0;
    }
    func_025748();
}
