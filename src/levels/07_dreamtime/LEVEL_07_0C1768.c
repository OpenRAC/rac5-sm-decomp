/* RAC5 role
 * Symbol: func_0C1768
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
 * Evidence: The body changes the fields of the settings record D_002082AC that
 *   func_0C20E8 shows in the menu D_002125D8, calls func_027FC8 to apply the
 *   volumes, writes the imported variable g_bProgressive and shows the seconds
 *   left with sprintf. The function that shows a help message
 *   (LEVEL_01:0x0B39F8) tests the field at 0x10 before the text and the one at
 *   0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster. The name subtitles is a guess.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C1768; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C1768 */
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

extern Settings *D_002082AC;
extern char D_00210D30[];
extern unsigned char D_00211E64;
extern unsigned int D_00211E68;
extern Menu D_002125D8;
extern unsigned int D_00212680;
extern unsigned short D_00212684;
extern unsigned char D_0021AA49;
extern char D_0033E6E0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern unsigned int func_08A0F0(int mask);
extern int func_08A098(int mask);
extern int func_0B8080(int sound);
extern void func_01AEE8(int state, int argument);
extern int func_0BEAE0(int mode);
extern void func_0C1758(void);
extern void func_027FC8(void);
extern int func_0BB708(Menu *menu, unsigned int pressed);
extern char *func_1354B0(int key);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(unsigned int level);
extern unsigned int func_0D8AB8(void);
extern void func_0D8D90(int keep);
extern unsigned int func_0B4B18(const void *blend);
extern void func_0C20E8(void);
extern void func_028070(void);
extern void func_027D50(void);

void func_0C1768(void)
{
    int confirm = 0;
    unsigned int pressed = func_08A0F0(0x6B10);
    unsigned int held = func_08A098(0x6B10);
    int first_volume = D_002082AC->volumes[0];
    int second_volume = D_002082AC->volumes[1];
    int changed;

    if (D_00212680 == 0) {
        if (pressed & 8) {
            func_0B8080(0);
            func_0B8080(7);
            func_01AEE8(4, 0);
        } else if (pressed & 0x1000) {
            func_0B8080(0);
            func_0B8080(7);
            func_0BEAE0(6);
        } else if (pressed & 0x4000) {
            D_00211E64 = 1;
            changed = 1;
            switch (D_002125D8.selected) {
            case 0:
                D_002082AC->subtitles = 1 - D_002082AC->subtitles;
                break;
            case 3:
                D_002082AC->help_text = 1 - D_002082AC->help_text;
                break;
            case 4:
                D_002082AC->help_voice = 1 - D_002082AC->help_voice;
                break;
            case 5:
                D_002082AC->widescreen = 1 - D_002082AC->widescreen;
                break;
            case 6:
                func_0C1758();
                break;
            case 7:
                D_002082AC->mode = (D_002082AC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B8080(11);
        } else if (pressed & 0xA0) {
            changed = 1;
            D_00211E64 = 1;
            switch (D_002125D8.selected) {
            case 0:
                D_002082AC->subtitles = 1 - D_002082AC->subtitles;
                break;
            case 3:
                D_002082AC->help_text = 1 - D_002082AC->help_text;
                break;
            case 4:
                D_002082AC->help_voice = 1 - D_002082AC->help_voice;
                break;
            case 5:
                D_002082AC->widescreen = 1 - D_002082AC->widescreen;
                break;
            case 6:
                func_0C1758();
                break;
            case 7:
                if (pressed & 0x80)
                    D_002082AC->mode = (D_002082AC->mode + 2) % 3;
                else
                    D_002082AC->mode = (D_002082AC->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0B8080(11);
        } else if (held & 0xA0) {
            D_00212684++;
            D_00211E64 = 1;
            changed = 1;
            switch (D_002125D8.selected) {
            case 1:
                if (held & 0x80)
                    D_002082AC->volumes[0] -= 5;
                else
                    D_002082AC->volumes[0] += 5;
                func_027FC8();
                break;
            case 2:
                if (held & 0x80)
                    D_002082AC->volumes[1] -= 5;
                else
                    D_002082AC->volumes[1] += 5;
                func_027FC8();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_00212684 >= 8.000159f)
                confirm = 1;
        } else {
            func_0BB708(&D_002125D8, pressed);
        }
    } else {
        switch (D_00212680) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_00212680 = 0;
            } else {
                func_0D8FB0(3, func_1354B0(0x312), func_1354B0(0x30B), func_1354B0(0x218));
                func_0D8FE8(10);
                D_00212680++;
            }
            break;
        case 2:
            switch (func_0D8AB8()) {
            case 2:
                D_00212680 = 0;
                func_0D8D90(0);
                break;
            case 1:
                D_0021AA49 = 1;
                D_00211E68 = 450;
                D_00212680++;
                g_bProgressive = 1;
                break;
            default:
                func_0D8FE8(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_00211E68 / 30 + 1 > 1)
                sprintf(D_0033E6E0, func_1354B0(0x313), D_00211E68 / 30 + 1);
            else
                sprintf(D_0033E6E0, func_1354B0(0x32F), D_00211E68 / 30 + 1);
            func_0D8FB0(5, D_0033E6E0, func_1354B0(0x217), func_1354B0(0x219));
            func_0D8FE8(10);
            answer = func_0D8AB8();
            if (answer == 1) {
                D_0021AA49 = 0;
                func_0D8D90(0);
                D_00212680 = 0;
                g_bProgressive = 1;
            } else {
                D_00211E68--;
                if (D_00211E68 == 0 || answer == 2) {
                    D_0021AA49 = 0;
                    func_0D8D90(0);
                    D_00212680 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    D_002125D8.color = func_0B4B18(D_00210D30);
    func_0C20E8();
    func_028070();
    if (confirm && (first_volume != D_002082AC->volumes[0] || second_volume != D_002082AC->volumes[1])) {
        func_0B8080(11);
        D_00212684 = 0;
    }
    func_027D50();
}
