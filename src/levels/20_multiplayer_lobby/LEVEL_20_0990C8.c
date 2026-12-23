/* RAC5 role
 * Symbol: func_0990C8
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
 * Evidence: The dialog writes g_bProgressive, func_0B0B78 shows a question
 *   from the texts of func_0E2118 and func_0B0680 returns the answer. The
 *   options are fields of the settings block D_00104194 that func_099A58 shows
 *   in the lines 0 and 3 to 7 of the menu D_0010EA30, and func_0224A8 applies
 *   the volumes at 0x18 and 0x1C. The single options are not named.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0990C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0990C8 */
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

extern Settings *D_00104194;
extern unsigned int D_0010D190;
extern unsigned int D_0010E2C4;
extern Menu D_0010EA30;
extern unsigned int D_0010EAD8;
extern struct {
    unsigned short frames;
} D_0010EADC;
extern unsigned char D_00116CD9;
extern char D_0019A560[];
extern unsigned char g_bProgressive;

extern int sprintf(char *out, const char *format, ...);
extern void func_016950(int state, int arg);
extern void func_022288(void);
extern void func_0224A8(void);
extern void func_022550(void);
extern int func_0671C8(int mask, unsigned int pad);
extern unsigned int func_067270(int mask, unsigned int pad);
extern unsigned int func_08BB18(const unsigned int *blend);
extern int func_08F6B0(int sound);
extern int func_092C28(Menu *menu, int buttons);
extern int func_096438(int mode);
extern unsigned int func_096550(void);
extern void func_0990B8(void);
extern void func_099A58(void);
extern unsigned int func_0B0680(void);
extern void func_0B0958(int keep);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(unsigned int level);
extern char *func_0E2118(int key);

static inline void Ask(int mode, const char *question, int yes_key, int no_key)
{
    const char *yes = func_0E2118(yes_key);
    const char *no = func_0E2118(no_key);

    func_0B0B78(mode, question, yes, no);
    func_0B0BB0(10);
}

void func_0990C8(void)
{
    int adjusted = 0;
    unsigned int pressed = func_067270(0x6B10, func_096550());
    unsigned int held = func_0671C8(0x6B10, func_096550());
    int first = D_00104194->volume18;
    int second = D_00104194->volume1C;

    if (D_0010EAD8 == 0) {
        if (pressed & 8) {
            func_08F6B0(0);
            func_08F6B0(7);
            func_016950(4, 0);
        } else if (pressed & 0x1000) {
            func_08F6B0(0);
            func_08F6B0(7);
            func_096438(6);
        } else if (pressed & 0x4000) {
            int changed = 1;

            switch (D_0010EA30.index) {
            case 0:
                D_00104194->option0C = 1 - D_00104194->option0C;
                break;
            case 3:
                D_00104194->option10 = 1 - D_00104194->option10;
                break;
            case 4:
                D_00104194->option14 = 1 - D_00104194->option14;
                break;
            case 5:
                D_00104194->option20 = 1 - D_00104194->option20;
                break;
            case 6:
                func_0990B8();
                break;
            case 7:
                D_00104194->mode = (D_00104194->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_08F6B0(0xB);
        } else if (pressed & 0xA0) {
            int changed = 1;

            switch (D_0010EA30.index) {
            case 0:
                D_00104194->option0C = 1 - D_00104194->option0C;
                break;
            case 3:
                D_00104194->option10 = 1 - D_00104194->option10;
                break;
            case 4:
                D_00104194->option14 = 1 - D_00104194->option14;
                break;
            case 5:
                D_00104194->option20 = 1 - D_00104194->option20;
                break;
            case 6:
                func_0990B8();
                break;
            case 7:
                if (pressed & 0x80)
                    D_00104194->mode = (D_00104194->mode + 2) % 3;
                else
                    D_00104194->mode = (D_00104194->mode + 1) % 3;
                break;
            default:
                changed = 0;
                break;
            }
            if (changed)
                func_08F6B0(0xB);
        } else if (held & 0xA0) {
            int changed = 1;

            D_0010EADC.frames++;
            switch (D_0010EA30.index) {
            case 1:
                if (held & 0x80)
                    D_00104194->volume18 -= 5;
                else
                    D_00104194->volume18 += 5;
                func_0224A8();
                break;
            case 2:
                if (held & 0x80)
                    D_00104194->volume1C -= 5;
                else
                    D_00104194->volume1C += 5;
                func_0224A8();
                break;
            default:
                changed = 0;
                break;
            }
            if (changed) {
                if (D_0010EADC.frames >= 8.000159f)
                    adjusted = 1;
            }
        } else {
            func_092C28(&D_0010EA30, pressed);
        }
    } else {
        switch (D_0010EAD8) {
        case 1:
            if (g_bProgressive) {
                g_bProgressive = 0;
                D_0010EAD8 = 0;
            } else {
                Ask(3, func_0E2118(0x312), 0x30B, 0x218);
                D_0010EAD8++;
            }
            break;
        case 2:
            switch (func_0B0680()) {
            case 2:
                D_0010EAD8 = 0;
                func_0B0958(0);
                break;
            case 1:
                D_00116CD9 = 1;
                D_0010E2C4 = 450;
                D_0010EAD8++;
                g_bProgressive = 1;
                break;
            default:
                func_0B0BB0(10);
                break;
            }
            break;
        case 3: {
            unsigned int answer;

            if (D_0010E2C4 / 30 + 1 > 1)
                sprintf(D_0019A560, func_0E2118(0x313), D_0010E2C4 / 30 + 1);
            else
                sprintf(D_0019A560, func_0E2118(0x32F), D_0010E2C4 / 30 + 1);
            Ask(5, D_0019A560, 0x217, 0x219);
            answer = func_0B0680();
            if (answer == 1) {
                D_00116CD9 = 0;
                func_0B0958(0);
                D_0010EAD8 = 0;
                g_bProgressive = 1;
            } else if (--D_0010E2C4 == 0 || answer == 2) {
                D_00116CD9 = 0;
                func_0B0958(0);
                D_0010EAD8 = 0;
                g_bProgressive = 0;
            }
            break;
        }
        }
    }
    D_0010EA30.color = func_08BB18(&D_0010D190);
    func_099A58();
    func_022550();
    if (adjusted) {
        if (first != D_00104194->volume18 || second != D_00104194->volume1C) {
            func_08F6B0(0xB);
            D_0010EADC.frames = 0;
        }
    }
    func_022288();
}
