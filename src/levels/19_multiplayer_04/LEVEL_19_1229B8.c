/* RAC5 role
 * Symbol: func_1229B8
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
 * Evidence: func_079AA0(0x6B10) is read after func_079880(1) and before
 *   func_079880(0), one mask of pressed buttons per player. func_0C5F20 draws
 *   a message with up to two options whose texts come from func_10F9D0,
 *   func_0C5A28 returns the answer. D_001BD9D0 is a menu with its selected
 *   line at 0x08, D_001BD208 holds the three rule values, the two floats at
 *   0x8 of D_001BDA80 are timers that must be zero before func_123688 or
 *   func_123818 may change a player's choice. The names of the rules are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1229B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1229B8 */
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

extern char D_001ABC30[];
extern Rules D_001BD208;
extern unsigned int D_001BD6FC;
extern unsigned int D_001BD700;
extern Menu D_001BD9D0;
extern Players D_001BDA80;
extern char D_001BDA90[];
extern char *D_001BDAB8;
extern unsigned int D_001BDABC;
extern unsigned char MCP_BypassBootMoviesOnComingBack;

extern int func_018918(int a0, int a1);
extern void func_079880(int index);
extern unsigned int func_079AA0(int value);
extern void func_0A0C18(char *text);
extern int func_0A0CB0(char *text);
extern int func_0A4928(int index);
extern int func_0A7FD0(Menu *menu, int buttons);
extern int func_0A82F0(Menu *menu, unsigned int index, int first, int second);
extern int func_0AB7E0(int a0);
extern int func_0C5A28(void);
extern void func_0C5D00(int a0);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10F9D0(int key);
extern int func_122960(int a0);
extern void func_123688(unsigned int player);
extern void func_123818(unsigned int player);

static __inline__ void Enable(Menu *menu, int enabled)
{
    if (menu != 0)
        menu->disabled = enabled ^ 1;
}

static __inline__ void AskToLeave(void)
{
    func_0A4928(0);
    D_001BD700 = D_001BD6FC;
    D_001BD6FC = 2;
}

static __inline__ void Start(void)
{
    if (func_122960(D_001BDA80.id[0]) && func_122960(D_001BDA80.id[1])) {
        func_0AB7E0(0x34);
    } else {
        D_001BDAB8 = func_10F9D0(0x6C4);
        func_0C5F20(2, D_001BDAB8, func_10F9D0(0x218), 0);
        D_001BDABC = D_001BD6FC;
        D_001BD6FC = 3;
    }
}

static __inline__ void Next(unsigned int player)
{
    if (D_001BDA80.wait[player] == 0.0f) {
        func_0A4928(11);
        func_123688(player);
    }
}

static __inline__ void Previous(unsigned int player)
{
    if (D_001BDA80.wait[player] == 0.0f) {
        func_0A4928(11);
        func_123818(player);
    }
}

void func_1229B8(void)
{
    unsigned int pressed;
    unsigned int other;

    pressed = func_079AA0(0x6B10);
    func_079880(1);
    other = func_079AA0(0x6B10);
    func_079880(0);
    switch (D_001BD6FC) {
    case 2: {
        const char *text = func_10F9D0(0x214);
        const char *yes = func_10F9D0(0x30A);
        int answer;

        func_0C5F20(3, text, yes, func_10F9D0(0x218));
        answer = func_0C5A28();
        if (answer != 0) {
            func_0C5D00(0);
            if (answer == 1) {
                MCP_BypassBootMoviesOnComingBack = 1;
                func_018918(0, 1);
            } else if (answer == 2) {
                D_001BD6FC = D_001BD700;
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
            switch (D_001BD9D0.selected) {
            case 0:
                func_0A4928(11);
                if (D_001BD208.friendly_fire == 1)
                    D_001BD208.friendly_fire = 0;
                else
                    D_001BD208.friendly_fire++;
                break;
            case 1:
                func_0A4928(11);
                if (D_001BD208.mode == 2)
                    D_001BD208.mode = 0;
                else
                    D_001BD208.mode++;
                if (D_001BD208.mode == 1)
                    D_001BD208.mode = 2;
                break;
            case 2:
                func_0A4928(11);
                if (D_001BD208.limit == 3)
                    D_001BD208.limit = 0;
                else
                    D_001BD208.limit++;
                break;
            }
        } else if (pressed & 0x80) {
            switch (D_001BD9D0.selected) {
            case 0:
                func_0A4928(11);
                if (D_001BD208.friendly_fire == 0)
                    D_001BD208.friendly_fire = 1;
                else
                    D_001BD208.friendly_fire--;
                break;
            case 1:
                func_0A4928(11);
                if (D_001BD208.mode == 0)
                    D_001BD208.mode = 2;
                else
                    D_001BD208.mode--;
                if (D_001BD208.mode == 1)
                    D_001BD208.mode = 0;
                break;
            case 2:
                func_0A4928(11);
                if (D_001BD208.limit == 0)
                    D_001BD208.limit = 3;
                else
                    D_001BD208.limit--;
                break;
            }
        } else if (pressed & 0x40) {
            if (D_001BD9D0.selected == 2) {
                D_001BD6FC = 1;
                func_0A4928(8);
            } else {
                func_0A7FD0(&D_001BD9D0, pressed);
            }
        } else if (pressed & 0x10) {
            if (D_001BD9D0.selected == 0) {
                D_001BD6FC = 1;
                func_0A4928(8);
            } else {
                func_0A7FD0(&D_001BD9D0, pressed);
            }
        } else {
            func_0A7FD0(&D_001BD9D0, pressed);
        }
        Enable(&D_001BD9D0, D_001BD6FC != 1);
        D_001BD9D0.font = func_0A0CB0(D_001ABC30);
        if (D_001BD208.mode == 2) {
            D_001BD208.friendly_fire = 1;
            func_0A82F0(&D_001BD9D0, 0, 0, 1);
        } else {
            func_0A82F0(&D_001BD9D0, 0, 1, 1);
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
            D_001BD6FC = 0;
            D_001BD9D0.selected = 0;
            func_0A4928(8);
        } else if (pressed & 0x10) {
            D_001BD6FC = 0;
            D_001BD9D0.selected = 2;
            func_0A4928(8);
        }
        break;
    case 3:
        func_0C5F20(2, D_001BDAB8, func_10F9D0(0x218), 0);
        if (func_0C5A28() == 2) {
            func_0C5D00(0);
            D_001BD6FC = D_001BDABC;
        }
        break;
    }
    if (other & 0x20)
        Next(1);
    else if (other & 0x80)
        Previous(1);
    func_0A0C18(D_001BDA90);
}
