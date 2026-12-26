/* RAC5 role
 * Symbol: func_0BF708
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
 * Evidence: The body changes the fields of the settings record D_001F3FAC that
 *   func_0C0088 shows in the menu D_001FE2D8, calls func_027C68 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BF708; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BF708 */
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

extern Settings *D_001F3FAC;
extern char D_001FCA30[];
extern unsigned char D_001FDB64;
extern unsigned int D_001FDB68;
extern Menu D_001FE2D8;
extern unsigned int D_001FE380;
extern unsigned short D_001FE384;
extern unsigned char D_00206749;
extern char D_00328DE0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_088020(int mask);
extern int func_087FC8(int mask);
extern int func_0B6020(int sound);
extern void func_01A828(int state, int argument);
extern int func_0BCA80(int mode);
extern void func_0BF6F8(void);
extern void func_027C68(void);
extern int func_0B96A8(Menu *menu, unsigned int pressed);
extern char *func_1324B0(int key);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(unsigned int level);
extern unsigned int func_0D6A58(void);
extern void func_0D6D30(int keep);
extern unsigned int func_0B2AB8(const void *blend);
extern void func_0C0088(void);
extern void func_027D10(void);
extern void func_0279F0(void);

void func_0BF708(void)
{
    int confirm = 0;
    unsigned int pressed = func_088020(0x6B10);
    unsigned int held = func_087FC8(0x6B10);
    int first_volume = D_001F3FAC->volumes[0];
    int second_volume = D_001F3FAC->volumes[1];
    int changed;

    if (D_001FE380 == 0) {
        if (pressed & 8) {
            func_0B6020(0);
            func_0B6020(7);
            func_01A828(4, 0);
        } else if (pressed & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            func_0BCA80(6);
        } else if (pressed & 0x4000) {
            D_001FDB64 = 1;
            changed = 1;
            switch (D_001FE2D8.selected) {
            case 0:
                D_001F3FAC->subtitles = 1 - D_001F3FAC->subtitles;
                break;
            case 3:
                D_001F3FAC->help_text = 1 - D_001F3FAC->help_text;
                break;
            case 4:
                D_001F3FAC->help_voice = 1 - D_001F3FAC->help_voice;
                break;
            case 5:
                D_001F3FAC->widescreen = 1 - D_001F3FAC->widescreen;
                break;
            case 6:
                func_0BF6F8();
                break;
            case 7:
                D_001F3FAC->mode = (D_001F3FAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B6020(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_001FDB64 = 1;
            switch (D_001FE2D8.selected) {
            case 0:
                D_001F3FAC->subtitles = 1 - D_001F3FAC->subtitles;
                break;
            case 3:
                D_001F3FAC->help_text = 1 - D_001F3FAC->help_text;
                break;
            case 4:
                D_001F3FAC->help_voice = 1 - D_001F3FAC->help_voice;
                break;
            case 5:
                D_001F3FAC->widescreen = 1 - D_001F3FAC->widescreen;
                break;
            case 6:
                func_0BF6F8();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001F3FAC->mode = (D_001F3FAC->mode + 2) % 3;
                else
                    D_001F3FAC->mode = (D_001F3FAC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B6020(11);
        } else if (held & 0xA0) {
            D_001FE384++;
            D_001FDB64 = 1;
            changed = 1;
            switch (D_001FE2D8.selected) {
            case 1:
                if (held & 0x80)
                    D_001F3FAC->volumes[0] -= 5;
                else
                    D_001F3FAC->volumes[0] += 5;
                func_027C68();
                break;
            case 2:
                if (held & 0x80)
                    D_001F3FAC->volumes[1] -= 5;
                else
                    D_001F3FAC->volumes[1] += 5;
                func_027C68();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_001FE384 >= 8.000159f)
                confirm = 1;
        } else {
            func_0B96A8(&D_001FE2D8, pressed);
        }
    } else {
        switch (D_001FE380) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001FE380 = 0;
            } else {
                func_0D6F50(3, func_1324B0(0x312), func_1324B0(0x30B), func_1324B0(0x218));
                func_0D6F88(10);
                D_001FE380++;
            }
            break;
        case 2:
            switch (func_0D6A58()) {
            case 2:
                D_001FE380 = 0;
                func_0D6D30(0);
                break;
            case 1:
                D_00206749 = 1;
                D_001FDB68 = 450;
                D_001FE380++;
                g_bProgressive = 1;
                break;
            default:
                func_0D6F88(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001FDB68 / 30 + 1 > 1)
                sprintf(D_00328DE0, func_1324B0(0x313), D_001FDB68 / 30 + 1);
            else
                sprintf(D_00328DE0, func_1324B0(0x32F), D_001FDB68 / 30 + 1);
            func_0D6F50(5, D_00328DE0, func_1324B0(0x217), func_1324B0(0x219));
            func_0D6F88(10);
            answer = func_0D6A58();
            if (answer == 1) {
                D_00206749 = 0;
                func_0D6D30(0);
                D_001FE380 = 0;
                g_bProgressive = 1;
            } else {
                D_001FDB68--;
                if (D_001FDB68 == 0 || answer == 2) {
                    D_00206749 = 0;
                    func_0D6D30(0);
                    D_001FE380 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_001FE2D8.color = func_0B2AB8(D_001FCA30);
    func_0C0088();
    func_027D10();
    if (confirm && (first_volume != D_001F3FAC->volumes[0] || second_volume != D_001F3FAC->volumes[1])) {
        func_0B6020(11);
        D_001FE384 = 0;
    }
    func_0279F0();
}
