/* RAC5 role
 * Symbol: func_0ADB70
 * Name: UpdateOptionsMenu
 * Kind: descriptive
 * Subsystem: Menu / Options
 * Confidence: high
 * Behavior: Runs one frame of the options screen. With no question open it
 *   leaves the screen on two of the buttons, switches the selected option on
 *   the confirm button or with left and right, and changes one of the two
 *   volumes in steps of 5 while left or right is held. Otherwise it runs the
 *   progressive scan dialog: a first question, then the mode is turned on with
 *   a 450 frame countdown and the player must confirm it, or it is turned off
 *   again.
 * Evidence: The dialog writes g_bProgressive, func_0C5620 shows a question
 *   from the texts of func_10DFE0 and func_0C5128 returns the answer. The
 *   options are fields of the settings block D_001A2F34 that func_0AE500 shows
 *   in the lines 0 and 3 to 7 of the menu D_001AD7D0, and func_024F38 applies
 *   the volumes at 0x18 and 0x1C. The single options are not named.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0ADB70; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0ADB70 */
typedef struct {
    int unk00;
    int unk04;
    int index;
    char pad0C[0x10];
    unsigned int color;
} Menu;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    int volume18;
    int volume1C;
    int option20;
    char pad24[0x2C];
    unsigned int mode;
} Settings;

extern Settings *D_001A2F34;
extern unsigned int D_001ABF30;
extern unsigned int D_001AD064;
extern Menu D_001AD7D0;
extern unsigned int D_001AD878;
extern struct {
    unsigned short frames;
} D_001AD87C;
extern unsigned char D_001B5A79;
extern char D_002770A0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern void func_0181E0(int state, int arg);
extern void func_024CC0(void);
extern void func_024F38(void);
extern void func_024FE0(void);
extern int func_078ED8(int mask, unsigned int pad);
extern unsigned int func_078F80(int mask, unsigned int pad);
extern unsigned int func_0A0430(const unsigned int *blend);
extern int func_0A40A8(int sound);
extern int func_0A76D0(Menu *menu, int buttons);
extern int func_0AAEE0(int mode);
extern unsigned int func_0AAFF8(void);
extern void func_0ADB60(void);
extern void func_0AE500(void);
extern unsigned int func_0C5128(void);
extern void func_0C5400(int keep);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(unsigned int level);
extern char *func_10DFE0(int key);

static inline void Ask(int mode, const char *question, int yes_key, int no_key)
{
    const char *yes = func_10DFE0(yes_key);
    const char *no = func_10DFE0(no_key);

    func_0C5620(mode, question, yes, no);
    func_0C5658(10);
}

void func_0ADB70(void)
{
    int adjusted = 0;
    unsigned int pressed = func_078F80(0x6B10, func_0AAFF8());
    unsigned int held = func_078ED8(0x6B10, func_0AAFF8());
    int first = D_001A2F34->volume18;
    int second = D_001A2F34->volume1C;

    if (D_001AD878 == 0) {
        if (pressed & 8) {
            func_0A40A8(0);
            func_0A40A8(7);
            func_0181E0(4, 0);
        } else if (pressed & 0x1000) {
            func_0A40A8(0);
            func_0A40A8(7);
            func_0AAEE0(6);
        } else if (pressed & 0x4000) {
            int changed = 1;

            switch (D_001AD7D0.index) {
            case 0:
                D_001A2F34->option0C = 1 - D_001A2F34->option0C;
                break;
            case 3:
                D_001A2F34->option10 = 1 - D_001A2F34->option10;
                break;
            case 4:
                D_001A2F34->option14 = 1 - D_001A2F34->option14;
                break;
            case 5:
                D_001A2F34->option20 = 1 - D_001A2F34->option20;
                break;
            case 6:
                func_0ADB60();
                break;
            case 7:
                D_001A2F34->mode = (D_001A2F34->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A40A8(0xB);
        } else if (pressed & 0xA0) {
            int changed = 1;

            switch (D_001AD7D0.index) {
            case 0:
                D_001A2F34->option0C = 1 - D_001A2F34->option0C;
                break;
            case 3:
                D_001A2F34->option10 = 1 - D_001A2F34->option10;
                break;
            case 4:
                D_001A2F34->option14 = 1 - D_001A2F34->option14;
                break;
            case 5:
                D_001A2F34->option20 = 1 - D_001A2F34->option20;
                break;
            case 6:
                func_0ADB60();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001A2F34->mode = (D_001A2F34->mode + 2) % 3;
                else
                    D_001A2F34->mode = (D_001A2F34->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A40A8(0xB);
        } else if (held & 0xA0) {
            int changed = 1;

            D_001AD87C.frames++;
            switch (D_001AD7D0.index) {
            case 1:
                if (held & 0x80)
                    D_001A2F34->volume18 -= 5;
                else
                    D_001A2F34->volume18 += 5;
                func_024F38();
                break;
            case 2:
                if (held & 0x80)
                    D_001A2F34->volume1C -= 5;
                else
                    D_001A2F34->volume1C += 5;
                func_024F38();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                if (D_001AD87C.frames >= 8.000159f)
                    adjusted = 1;
            }
        } else {
            func_0A76D0(&D_001AD7D0, pressed);
        }
    } else {
        switch (D_001AD878) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001AD878 = 0;
            } else {
                Ask(3, func_10DFE0(0x312), 0x30B, 0x218);
                D_001AD878++;
            }
            break;
        case 2:
            switch (func_0C5128()) {
            case 2:
                D_001AD878 = 0;
                func_0C5400(0);
                break;
            case 1:
                D_001B5A79 = 1;
                D_001AD064 = 450;
                D_001AD878++;
                g_bProgressive = 1;
                break;
            default:
                func_0C5658(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001AD064 / 30 + 1 > 1)
                sprintf(D_002770A0, func_10DFE0(0x313), D_001AD064 / 30 + 1);
            else
                sprintf(D_002770A0, func_10DFE0(0x32F), D_001AD064 / 30 + 1);
            Ask(5, D_002770A0, 0x217, 0x219);
            answer = func_0C5128();
            if (answer == 1) {
                D_001B5A79 = 0;
                func_0C5400(0);
                D_001AD878 = 0;
                g_bProgressive = 1;
            } else if (--D_001AD064 == 0 || answer == 2) {
                D_001B5A79 = 0;
                func_0C5400(0);
                D_001AD878 = 0;
                g_bProgressive = 0;
            }
            break;
        }
        }
    }
    D_001AD7D0.color = func_0A0430(&D_001ABF30);
    func_0AE500();
    func_024FE0();
    if (adjusted) {
        if (first != D_001A2F34->volume18 || second != D_001A2F34->volume1C) {
            func_0A40A8(0xB);
            D_001AD87C.frames = 0;
        }
    }
    func_024CC0();
}
