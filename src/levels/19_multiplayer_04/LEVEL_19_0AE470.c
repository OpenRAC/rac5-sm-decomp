/* RAC5 role
 * Symbol: func_0AE470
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
 * Evidence: The dialog writes g_bProgressive, func_0C5F20 shows a question
 *   from the texts of func_10F9D0 and func_0C5A28 returns the answer. The
 *   options are fields of the settings block D_001A2C34 that func_0AEE00 shows
 *   in the lines 0 and 3 to 7 of the menu D_001AD4D0, and func_025530 applies
 *   the volumes at 0x18 and 0x1C. The single options are not named.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AE470; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AE470 */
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

extern Settings *D_001A2C34;
extern unsigned int D_001ABC30;
extern unsigned int D_001ACD64;
extern Menu D_001AD4D0;
extern unsigned int D_001AD578;
extern struct {
    unsigned short frames;
} D_001AD57C;
extern unsigned char D_001B5779;
extern char D_00276EA0[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern void func_018898(int state, int arg);
extern void func_0252B8(void);
extern void func_025530(void);
extern void func_0255D8(void);
extern int func_079A40(int mask, unsigned int pad);
extern unsigned int func_079AE8(int mask, unsigned int pad);
extern unsigned int func_0A0CB0(const unsigned int *blend);
extern int func_0A4928(int sound);
extern int func_0A7FD0(Menu *menu, int buttons);
extern int func_0AB7E0(int mode);
extern unsigned int func_0AB8F8(void);
extern void func_0AE460(void);
extern void func_0AEE00(void);
extern unsigned int func_0C5A28(void);
extern void func_0C5D00(int keep);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(unsigned int level);
extern char *func_10F9D0(int key);

static inline void Ask(int mode, const char *question, int yes_key, int no_key)
{
    const char *yes = func_10F9D0(yes_key);
    const char *no = func_10F9D0(no_key);

    func_0C5F20(mode, question, yes, no);
    func_0C5F58(10);
}

void func_0AE470(void)
{
    int adjusted = 0;
    unsigned int pressed = func_079AE8(0x6B10, func_0AB8F8());
    unsigned int held = func_079A40(0x6B10, func_0AB8F8());
    int first = D_001A2C34->volume18;
    int second = D_001A2C34->volume1C;

    if (D_001AD578 == 0) {
        if (pressed & 8) {
            func_0A4928(0);
            func_0A4928(7);
            func_018898(4, 0);
        } else if (pressed & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            func_0AB7E0(6);
        } else if (pressed & 0x4000) {
            int changed = 1;

            switch (D_001AD4D0.index) {
            case 0:
                D_001A2C34->option0C = 1 - D_001A2C34->option0C;
                break;
            case 3:
                D_001A2C34->option10 = 1 - D_001A2C34->option10;
                break;
            case 4:
                D_001A2C34->option14 = 1 - D_001A2C34->option14;
                break;
            case 5:
                D_001A2C34->option20 = 1 - D_001A2C34->option20;
                break;
            case 6:
                func_0AE460();
                break;
            case 7:
                D_001A2C34->mode = (D_001A2C34->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A4928(0xB);
        } else if (pressed & 0xA0) {
            int changed = 1;

            switch (D_001AD4D0.index) {
            case 0:
                D_001A2C34->option0C = 1 - D_001A2C34->option0C;
                break;
            case 3:
                D_001A2C34->option10 = 1 - D_001A2C34->option10;
                break;
            case 4:
                D_001A2C34->option14 = 1 - D_001A2C34->option14;
                break;
            case 5:
                D_001A2C34->option20 = 1 - D_001A2C34->option20;
                break;
            case 6:
                func_0AE460();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001A2C34->mode = (D_001A2C34->mode + 2) % 3;
                else
                    D_001A2C34->mode = (D_001A2C34->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A4928(0xB);
        } else if (held & 0xA0) {
            int changed = 1;

            D_001AD57C.frames++;
            switch (D_001AD4D0.index) {
            case 1:
                if (held & 0x80)
                    D_001A2C34->volume18 -= 5;
                else
                    D_001A2C34->volume18 += 5;
                func_025530();
                break;
            case 2:
                if (held & 0x80)
                    D_001A2C34->volume1C -= 5;
                else
                    D_001A2C34->volume1C += 5;
                func_025530();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                if (D_001AD57C.frames >= 8.000159f)
                    adjusted = 1;
            }
        } else {
            func_0A7FD0(&D_001AD4D0, pressed);
        }
    } else {
        switch (D_001AD578) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001AD578 = 0;
            } else {
                Ask(3, func_10F9D0(0x312), 0x30B, 0x218);
                D_001AD578++;
            }
            break;
        case 2:
            switch (func_0C5A28()) {
            case 2:
                D_001AD578 = 0;
                func_0C5D00(0);
                break;
            case 1:
                D_001B5779 = 1;
                D_001ACD64 = 450;
                D_001AD578++;
                g_bProgressive = 1;
                break;
            default:
                func_0C5F58(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001ACD64 / 30 + 1 > 1)
                sprintf(D_00276EA0, func_10F9D0(0x313), D_001ACD64 / 30 + 1);
            else
                sprintf(D_00276EA0, func_10F9D0(0x32F), D_001ACD64 / 30 + 1);
            Ask(5, D_00276EA0, 0x217, 0x219);
            answer = func_0C5A28();
            if (answer == 1) {
                D_001B5779 = 0;
                func_0C5D00(0);
                D_001AD578 = 0;
                g_bProgressive = 1;
            } else if (--D_001ACD64 == 0 || answer == 2) {
                D_001B5779 = 0;
                func_0C5D00(0);
                D_001AD578 = 0;
                g_bProgressive = 0;
            }
            break;
        }
        }
    }
    D_001AD4D0.color = func_0A0CB0(&D_001ABC30);
    func_0AEE00();
    func_0255D8();
    if (adjusted) {
        if (first != D_001A2C34->volume18 || second != D_001A2C34->volume1C) {
            func_0A4928(0xB);
            D_001AD57C.frames = 0;
        }
    }
    func_0252B8();
}
