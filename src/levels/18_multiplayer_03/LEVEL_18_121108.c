/* RAC5 role
 * Symbol: func_121108
 * Name: UpdateMatchSetupScreen
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu
 * Confidence: medium
 * Behavior: Handles the input of the split screen match setup once per
 *   frame. In the rule menu the left and right buttons change three rule
 *   values, each wrapping around, and moving past the first or last line
 *   switches to the team row, where the same buttons change the choice of
 *   player one. The start button begins the match when both players are ready
 *   and otherwise opens a message, the back button opens a question about
 *   leaving, which can end the session. Player two can always change its own
 *   choice, and the menu lines are enabled according to the rules.
 * Evidence: func_078F38(0x6B10) is read after func_078D18(1) and before
 *   func_078D18(0), one mask of pressed buttons per player. func_0C5620 draws
 *   a message with up to two options whose texts come from func_10DFE0,
 *   func_0C5128 returns the answer. D_001BDCD8 is a menu with its selected
 *   line at 0x08, D_001BD510 holds the three rule values, the two floats at
 *   0x8 of D_001BDD88 are timers that must be zero before func_121DD8 or
 *   func_121F68 may change a player's choice. The names of the rules are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x121108; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x121108 */
typedef struct {
    char pad00[8];
    unsigned int selected;
    char pad0C[0x1C - 0x0C];
    int font;
    char pad20[0xA4 - 0x20];
    unsigned char disabled;
} Menu;

typedef struct {
    int friendly_fire;
    int mode;
    int limit;
} Rules;

typedef struct {
    int id[2];
    float wait[2];
} Players;

extern char D_001ABF30[];
extern Rules D_001BD510;
extern unsigned int D_001BDA04;
extern unsigned int D_001BDA08;
extern Menu D_001BDCD8;
extern Players D_001BDD88;
extern char D_001BDD98[];
extern char *D_001BDDC0;
extern unsigned int D_001BDDC4;
extern unsigned char MCP_BypassBootMoviesOnComingBack;

extern int func_018260(int a0, int a1);
extern void func_078D18(int index);
extern unsigned int func_078F38(int value);
extern void func_0A0398(char *text);
extern int func_0A0430(char *text);
extern int func_0A40A8(int index);
extern int func_0A76D0(Menu *menu, int buttons);
extern int func_0A79F0(Menu *menu, unsigned int index, int first, int second);
extern int func_0AAEE0(int a0);
extern int func_0C5128(void);
extern void func_0C5400(int a0);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10DFE0(int key);
extern int func_1210B0(int a0);
extern void func_121DD8(unsigned int player);
extern void func_121F68(unsigned int player);

static __inline__ void Enable(Menu *menu, int enabled)
{
    if (menu != 0)
        menu->disabled = enabled ^ 1;
}

static __inline__ void AskToLeave(void)
{
    func_0A40A8(0);
    D_001BDA08 = D_001BDA04;
    D_001BDA04 = 2;
}

static __inline__ void Start(void)
{
    if (func_1210B0(D_001BDD88.id[0]) && func_1210B0(D_001BDD88.id[1])) {
        func_0AAEE0(0x34);
    } else {
        D_001BDDC0 = func_10DFE0(0x6C4);
        func_0C5620(2, D_001BDDC0, func_10DFE0(0x218), 0);
        D_001BDDC4 = D_001BDA04;
        D_001BDA04 = 3;
    }
}

static __inline__ void Next(unsigned int player)
{
    if (D_001BDD88.wait[player] == 0.0f) {
        func_0A40A8(11);
        func_121DD8(player);
    }
}

static __inline__ void Previous(unsigned int player)
{
    if (D_001BDD88.wait[player] == 0.0f) {
        func_0A40A8(11);
        func_121F68(player);
    }
}

void func_121108(void)
{
    unsigned int pressed;
    unsigned int other;

    pressed = func_078F38(0x6B10);
    func_078D18(1);
    other = func_078F38(0x6B10);
    func_078D18(0);
    switch (D_001BDA04) {
    case 2: {
        const char *text = func_10DFE0(0x214);
        const char *yes = func_10DFE0(0x30A);
        int answer;

        func_0C5620(3, text, yes, func_10DFE0(0x218));
        answer = func_0C5128();
        if (answer != 0) {
            func_0C5400(0);
            if (answer == 1) {
                MCP_BypassBootMoviesOnComingBack = 1;
                func_018260(0, 1);
            } else if (answer == 2) {
                D_001BDA04 = D_001BDA08;
            }
        }
        break;
    }
    case 0:
        if (pressed & 0x1000) {
            AskToLeave();
            return;
        }
        if (pressed & 0x4000) {
            Start();
            break;
        }
        if (pressed & 0x20) {
            switch (D_001BDCD8.selected) {
            case 0:
                func_0A40A8(11);
                if (D_001BD510.friendly_fire == 1)
                    D_001BD510.friendly_fire = 0;
                else
                    D_001BD510.friendly_fire++;
                break;
            case 1:
                func_0A40A8(11);
                if (D_001BD510.mode == 2)
                    D_001BD510.mode = 0;
                else
                    D_001BD510.mode++;
                if (D_001BD510.mode == 1)
                    D_001BD510.mode = 2;
                break;
            case 2:
                func_0A40A8(11);
                if (D_001BD510.limit == 3)
                    D_001BD510.limit = 0;
                else
                    D_001BD510.limit++;
                break;
            }
        } else if (pressed & 0x80) {
            switch (D_001BDCD8.selected) {
            case 0:
                func_0A40A8(11);
                if (D_001BD510.friendly_fire == 0)
                    D_001BD510.friendly_fire = 1;
                else
                    D_001BD510.friendly_fire--;
                break;
            case 1:
                func_0A40A8(11);
                if (D_001BD510.mode == 0)
                    D_001BD510.mode = 2;
                else
                    D_001BD510.mode--;
                if (D_001BD510.mode == 1)
                    D_001BD510.mode = 0;
                break;
            case 2:
                func_0A40A8(11);
                if (D_001BD510.limit == 0)
                    D_001BD510.limit = 3;
                else
                    D_001BD510.limit--;
                break;
            }
        } else if (pressed & 0x40) {
            if (D_001BDCD8.selected == 2) {
                D_001BDA04 = 1;
                func_0A40A8(8);
            } else {
                func_0A76D0(&D_001BDCD8, pressed);
            }
        } else if (pressed & 0x10) {
            if (D_001BDCD8.selected == 0) {
                D_001BDA04 = 1;
                func_0A40A8(8);
            } else {
                func_0A76D0(&D_001BDCD8, pressed);
            }
        } else {
            func_0A76D0(&D_001BDCD8, pressed);
        }
        Enable(&D_001BDCD8, D_001BDA04 != 1);
        D_001BDCD8.font = func_0A0430(D_001ABF30);
        if (D_001BD510.mode == 2) {
            D_001BD510.friendly_fire = 1;
            func_0A79F0(&D_001BDCD8, 0, 0, 1);
        } else {
            func_0A79F0(&D_001BDCD8, 0, 1, 1);
        }
        break;
    case 1:
        if (pressed & 0x1000) {
            AskToLeave();
            return;
        }
        if (pressed & 0x4000) {
            Start();
        } else if (pressed & 0x20) {
            Next(0);
        } else if (pressed & 0x80) {
            Previous(0);
        } else if (pressed & 0x40) {
            D_001BDA04 = 0;
            D_001BDCD8.selected = 0;
            func_0A40A8(8);
        } else if (pressed & 0x10) {
            D_001BDA04 = 0;
            D_001BDCD8.selected = 2;
            func_0A40A8(8);
        }
        break;
    case 3:
        func_0C5620(2, D_001BDDC0, func_10DFE0(0x218), 0);
        if (func_0C5128() == 2) {
            func_0C5400(0);
            D_001BDA04 = D_001BDDC4;
        }
        break;
    }
    if (other & 0x20)
        Next(1);
    else if (other & 0x80)
        Previous(1);
    func_0A0398(D_001BDD98);
}
