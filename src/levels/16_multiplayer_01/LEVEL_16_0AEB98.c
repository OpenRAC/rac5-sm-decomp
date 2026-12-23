/* RAC5 role
 * Symbol: func_0AEB98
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
 * Evidence: The dialog writes g_bProgressive, func_0C6648 shows a question
 *   from the texts of func_10F330 and func_0C6150 returns the answer. The
 *   options are fields of the settings block D_001A1AB4 that func_0AF528 shows
 *   in the lines 0 and 3 to 7 of the menu D_001AC350, and func_025988 applies
 *   the volumes at 0x18 and 0x1C. The single options are not named.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AEB98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AEB98 */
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

extern Settings *D_001A1AB4;
extern unsigned int D_001AAAB0;
extern unsigned int D_001ABBE4;
extern Menu D_001AC350;
extern unsigned int D_001AC3F8;
extern struct {
    unsigned short frames;
} D_001AC3FC;
extern unsigned char D_001B45F9;
extern char D_00276D20[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern void func_018B98(int state, int arg);
extern void func_025710(void);
extern void func_025988(void);
extern void func_025A30(void);
extern int func_079558(int mask, unsigned int pad);
extern unsigned int func_079600(int mask, unsigned int pad);
extern unsigned int func_0A1420(const unsigned int *blend);
extern int func_0A50B0(int sound);
extern int func_0A86F8(Menu *menu, int buttons);
extern int func_0ABF08(int mode);
extern unsigned int func_0AC020(void);
extern void func_0AEB88(void);
extern void func_0AF528(void);
extern unsigned int func_0C6150(void);
extern void func_0C6428(int keep);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(unsigned int level);
extern char *func_10F330(int key);

static inline void Ask(int mode, const char *question, int yes_key, int no_key)
{
    const char *yes = func_10F330(yes_key);
    const char *no = func_10F330(no_key);

    func_0C6648(mode, question, yes, no);
    func_0C6680(10);
}

void func_0AEB98(void)
{
    int adjusted = 0;
    unsigned int pressed = func_079600(0x6B10, func_0AC020());
    unsigned int held = func_079558(0x6B10, func_0AC020());
    int first = D_001A1AB4->volume18;
    int second = D_001A1AB4->volume1C;

    if (D_001AC3F8 == 0) {
        if (pressed & 8) {
            func_0A50B0(0);
            func_0A50B0(7);
            func_018B98(4, 0);
        } else if (pressed & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            func_0ABF08(6);
        } else if (pressed & 0x4000) {
            int changed = 1;

            switch (D_001AC350.index) {
            case 0:
                D_001A1AB4->option0C = 1 - D_001A1AB4->option0C;
                break;
            case 3:
                D_001A1AB4->option10 = 1 - D_001A1AB4->option10;
                break;
            case 4:
                D_001A1AB4->option14 = 1 - D_001A1AB4->option14;
                break;
            case 5:
                D_001A1AB4->option20 = 1 - D_001A1AB4->option20;
                break;
            case 6:
                func_0AEB88();
                break;
            case 7:
                D_001A1AB4->mode = (D_001A1AB4->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A50B0(0xB);
        } else if (pressed & 0xA0) {
            int changed = 1;

            switch (D_001AC350.index) {
            case 0:
                D_001A1AB4->option0C = 1 - D_001A1AB4->option0C;
                break;
            case 3:
                D_001A1AB4->option10 = 1 - D_001A1AB4->option10;
                break;
            case 4:
                D_001A1AB4->option14 = 1 - D_001A1AB4->option14;
                break;
            case 5:
                D_001A1AB4->option20 = 1 - D_001A1AB4->option20;
                break;
            case 6:
                func_0AEB88();
                break;
            case 7:
                if (pressed & 0x80)
                    D_001A1AB4->mode = (D_001A1AB4->mode + 2) % 3;
                else
                    D_001A1AB4->mode = (D_001A1AB4->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_0A50B0(0xB);
        } else if (held & 0xA0) {
            int changed = 1;

            D_001AC3FC.frames++;
            switch (D_001AC350.index) {
            case 1:
                if (held & 0x80)
                    D_001A1AB4->volume18 -= 5;
                else
                    D_001A1AB4->volume18 += 5;
                func_025988();
                break;
            case 2:
                if (held & 0x80)
                    D_001A1AB4->volume1C -= 5;
                else
                    D_001A1AB4->volume1C += 5;
                func_025988();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                if (D_001AC3FC.frames >= 8.000159f)
                    adjusted = 1;
            }
        } else {
            func_0A86F8(&D_001AC350, pressed);
        }
    } else {
        switch (D_001AC3F8) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_001AC3F8 = 0;
            } else {
                Ask(3, func_10F330(0x312), 0x30B, 0x218);
                D_001AC3F8++;
            }
            break;
        case 2:
            switch (func_0C6150()) {
            case 2:
                D_001AC3F8 = 0;
                func_0C6428(0);
                break;
            case 1:
                D_001B45F9 = 1;
                D_001ABBE4 = 450;
                D_001AC3F8++;
                g_bProgressive = 1;
                break;
            default:
                func_0C6680(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_001ABBE4 / 30 + 1 > 1)
                sprintf(D_00276D20, func_10F330(0x313), D_001ABBE4 / 30 + 1);
            else
                sprintf(D_00276D20, func_10F330(0x32F), D_001ABBE4 / 30 + 1);
            Ask(5, D_00276D20, 0x217, 0x219);
            answer = func_0C6150();
            if (answer == 1) {
                D_001B45F9 = 0;
                func_0C6428(0);
                D_001AC3F8 = 0;
                g_bProgressive = 1;
            } else if (--D_001ABBE4 == 0 || answer == 2) {
                D_001B45F9 = 0;
                func_0C6428(0);
                D_001AC3F8 = 0;
                g_bProgressive = 0;
            }
            break;
        }
        }
    }
    D_001AC350.color = func_0A1420(&D_001AAAB0);
    func_0AF528();
    func_025A30();
    if (adjusted) {
        if (first != D_001A1AB4->volume18 || second != D_001A1AB4->volume1C) {
            func_0A50B0(0xB);
            D_001AC3FC.frames = 0;
        }
    }
    func_025710();
}
