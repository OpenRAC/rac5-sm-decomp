/* RAC5 role
 * Symbol: func_01BA88
 * Name: UpdateOptionsScreen
 * Kind: descriptive
 * Subsystem: Frontend / Options menu
 * Confidence: high
 * Behavior: Runs the options screen of the front end once per frame. While
 *   no dialog is open, the back buttons leave the screen, the confirm button
 *   and left or right change the selected setting, and holding left or right
 *   moves the two volumes in steps of 5 with a sound every eight frames. The
 *   other states ask whether progressive scan should be turned on, turn it on,
 *   and count down 450 frames; without a confirmation it is turned off again.
 *   At the end the item texts, the two drawing steps and the fade colour of
 *   the menu are updated.
 * Evidence: g_bProgressive is a named import and the message keys 0x312, 0x313
 *   and 0x32F are the same as in the options menu of the levels (LEVEL_01
 *   0x0BF708). func_003590 passes the two volumes and the output mode to the
 *   sound system, func_0140E0 opens a dialog and func_013BF0 returns the answer.
 *   func_01C360 writes the item texts from the same settings. The function that
 *   shows a help message (LEVEL_01:0x0B39F8) tests the field at 0x10 before the
 *   text and the one at 0x14 before the voice, and the one at 0x20 is copied to
 *   MCP_WideScreenMaster.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x01BA88; one complete USA placement
 */

/* FRONTEND.REL:0x01BA88 */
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

extern Settings *D_00027E9C;
extern unsigned char D_00030381;
extern Menu D_00032528;
extern unsigned int D_000325D0;
extern unsigned int D_000325D4;
extern unsigned short D_000325D8;
extern char D_001976B8[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern void func_00AB70(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern unsigned int func_0056E8(int pad);
extern int func_005690(int pad);
extern int func_0145C8(int sound);
extern void func_001AE0(int state, int argument);
extern void func_01BA78(void);
extern void func_003590(void);
extern int func_012180(Menu *menu, int pressed);
extern char *func_01F778(int key);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(unsigned int level);
extern unsigned int func_013BF0(void);
extern void func_013EC0(int keep);
extern void func_01C360(void);
extern void func_003638(void);
extern void func_0033F0(void);
extern void *func_019500(void);
extern void func_011F40(void *blend);
extern unsigned int func_011FD8(const void *blend);

void func_01BA88(void)
{
    unsigned int pressed;
    unsigned int held;
    int changed;

    func_00AB70(0, 0xC0000000, 32, 32, 3, 0);
    pressed = func_0056E8(1);
    held = func_005690(1);
    if (D_000325D0 == 0) {
        if (pressed & 0x1008) {
            func_0145C8(0);
            func_0145C8(7);
            func_001AE0(11, 12);
        } else if (pressed & 0x4000) {
            changed = 1;
            switch (D_00032528.selected) {
            case 0:
                D_00027E9C->subtitles = 1 - D_00027E9C->subtitles;
                break;
            case 3:
                D_00027E9C->help_text = 1 - D_00027E9C->help_text;
                break;
            case 4:
                D_00027E9C->help_voice = 1 - D_00027E9C->help_voice;
                break;
            case 5:
                D_00027E9C->widescreen = 1 - D_00027E9C->widescreen;
                break;
            case 6:
                func_01BA78();
                break;
            case 7:
                D_00027E9C->mode = (D_00027E9C->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                func_0145C8(11);
            }
        } else if (pressed & 0xA0) {
            changed = 1;
            switch (D_00032528.selected) {
            case 0:
                D_00027E9C->subtitles = 1 - D_00027E9C->subtitles;
                break;
            case 3:
                D_00027E9C->help_text = 1 - D_00027E9C->help_text;
                break;
            case 4:
                D_00027E9C->help_voice = 1 - D_00027E9C->help_voice;
                break;
            case 5:
                D_00027E9C->widescreen = 1 - D_00027E9C->widescreen;
                break;
            case 6:
                func_01BA78();
                break;
            case 7:
                if (pressed & 0x80) {
                    D_00027E9C->mode = (D_00027E9C->mode + 2) % 3;
                } else {
                    D_00027E9C->mode = (D_00027E9C->mode + 1) % 3;
                }
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                func_0145C8(11);
            }
        } else if (held & 0xA0) {
            D_000325D8++;
            changed = 1;
            switch (D_00032528.selected) {
            case 1:
                D_00027E9C->volumes[0] = held & 0x80 ? D_00027E9C->volumes[0] - 5 : D_00027E9C->volumes[0] + 5;
                func_003590();
                break;
            case 2:
                D_00027E9C->volumes[1] = held & 0x80 ? D_00027E9C->volumes[1] - 5 : D_00027E9C->volumes[1] + 5;
                func_003590();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed && D_000325D8 >= 8) {
                func_0145C8(11);
                D_000325D8 = 0;
            }
        } else {
            func_012180(&D_00032528, pressed);
        }
    } else {
        switch (D_000325D0) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_000325D0 = 0;
            } else {
                func_0140E0(3, func_01F778(0x312), func_01F778(0x30B), func_01F778(0x218));
                func_014118(10);
                D_000325D0++;
            }
            break;
        case 2:
            switch (func_013BF0()) {
            case 2:
                D_000325D0 = 0;
                func_013EC0(0);
                break;
            case 1:
                D_00030381 = 1;
                D_000325D4 = 450;
                D_000325D0++;
                g_bProgressive = 1;
                break;
            default:
                func_014118(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_000325D4 / 30 + 1 > 1) {
                sprintf(D_001976B8, func_01F778(0x313), D_000325D4 / 30 + 1);
            } else {
                sprintf(D_001976B8, func_01F778(0x32F), D_000325D4 / 30 + 1);
            }
            func_0140E0(5, D_001976B8, func_01F778(0x217), func_01F778(0x219));
            func_014118(10);
            answer = func_013BF0();
            if (answer == 1) {
                D_00030381 = 0;
                func_013EC0(0);
                D_000325D0 = 0;
                g_bProgressive = 1;
            } else {
                D_000325D4--;
                if (D_000325D4 == 0 || answer == 2) {
                    D_00030381 = 0;
                    func_013EC0(0);
                    D_000325D0 = 0;
                    g_bProgressive = 0;
                }
            }
            break;
        }
        }
    }
    func_01C360();
    func_003638();
    func_0033F0();
    func_011F40(func_019500());
    D_00032528.color = func_011FD8(func_019500());
}
