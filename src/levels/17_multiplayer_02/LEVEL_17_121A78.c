/* RAC5 role
 * Symbol: func_121A78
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
 * Evidence: func_07A030(0x6B10) is read after func_079E10(1) and before
 *   func_079E10(0), one mask of pressed buttons per player. func_0C5B88 draws
 *   a message with up to two options whose texts come from func_10E8A8,
 *   func_0C5690 returns the answer. D_001AFE50 is a menu with its selected
 *   line at 0x08, D_001AF688 holds the three rule values, the two floats at
 *   0x8 of D_001AFF00 are timers that must be zero before func_122748 or
 *   func_1228D8 may change a player's choice. The names of the rules are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x121A78; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x121A78 */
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

extern char D_0019E0B0[];
extern Rules D_001AF688;
extern unsigned int D_001AFB7C;
extern unsigned int D_001AFB80;
extern Menu D_001AFE50;
extern Players D_001AFF00;
extern char D_001AFF10[];
extern char *D_001AFF38;
extern unsigned int D_001AFF3C;
extern unsigned char MCP_BypassBootMoviesOnComingBack;

extern int func_018598(int a0, int a1);
extern void func_079E10(int index);
extern unsigned int func_07A030(int value);
extern void func_0A0880(char *text);
extern int func_0A0918(char *text);
extern int func_0A4590(int index);
extern int func_0A7C38(Menu *menu, int buttons);
extern int func_0A7F58(Menu *menu, unsigned int index, int first, int second);
extern int func_0AB448(int a0);
extern int func_0C5690(void);
extern void func_0C5968(int a0);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10E8A8(int key);
extern int func_121A20(int a0);
extern void func_122748(unsigned int player);
extern void func_1228D8(unsigned int player);

static __inline__ void Enable(Menu *menu, int enabled)
{
    if (menu != 0)
        menu->disabled = enabled ^ 1;
}

static __inline__ void AskToLeave(void)
{
    func_0A4590(0);
    D_001AFB80 = D_001AFB7C;
    D_001AFB7C = 2;
}

static __inline__ void Start(void)
{
    if (func_121A20(D_001AFF00.id[0]) && func_121A20(D_001AFF00.id[1])) {
        func_0AB448(0x34);
    } else {
        D_001AFF38 = func_10E8A8(0x6C4);
        func_0C5B88(2, D_001AFF38, func_10E8A8(0x218), 0);
        D_001AFF3C = D_001AFB7C;
        D_001AFB7C = 3;
    }
}

static __inline__ void Next(unsigned int player)
{
    if (D_001AFF00.wait[player] == 0.0f) {
        func_0A4590(11);
        func_122748(player);
    }
}

static __inline__ void Previous(unsigned int player)
{
    if (D_001AFF00.wait[player] == 0.0f) {
        func_0A4590(11);
        func_1228D8(player);
    }
}

void func_121A78(void)
{
    unsigned int pressed;
    unsigned int other;

    pressed = func_07A030(0x6B10);
    func_079E10(1);
    other = func_07A030(0x6B10);
    func_079E10(0);
    switch (D_001AFB7C) {
    case 2: {
        const char *text = func_10E8A8(0x214);
        const char *yes = func_10E8A8(0x30A);
        int answer;

        func_0C5B88(3, text, yes, func_10E8A8(0x218));
        answer = func_0C5690();
        if (answer != 0) {
            func_0C5968(0);
            if (answer == 1) {
                MCP_BypassBootMoviesOnComingBack = 1;
                func_018598(0, 1);
            } else if (answer == 2) {
                D_001AFB7C = D_001AFB80;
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
            switch (D_001AFE50.selected) {
            case 0:
                func_0A4590(11);
                if (D_001AF688.friendly_fire == 1)
                    D_001AF688.friendly_fire = 0;
                else
                    D_001AF688.friendly_fire++;
                break;
            case 1:
                func_0A4590(11);
                if (D_001AF688.mode == 2)
                    D_001AF688.mode = 0;
                else
                    D_001AF688.mode++;
                if (D_001AF688.mode == 1)
                    D_001AF688.mode = 2;
                break;
            case 2:
                func_0A4590(11);
                if (D_001AF688.limit == 3)
                    D_001AF688.limit = 0;
                else
                    D_001AF688.limit++;
                break;
            }
        } else if (pressed & 0x80) {
            switch (D_001AFE50.selected) {
            case 0:
                func_0A4590(11);
                if (D_001AF688.friendly_fire == 0)
                    D_001AF688.friendly_fire = 1;
                else
                    D_001AF688.friendly_fire--;
                break;
            case 1:
                func_0A4590(11);
                if (D_001AF688.mode == 0)
                    D_001AF688.mode = 2;
                else
                    D_001AF688.mode--;
                if (D_001AF688.mode == 1)
                    D_001AF688.mode = 0;
                break;
            case 2:
                func_0A4590(11);
                if (D_001AF688.limit == 0)
                    D_001AF688.limit = 3;
                else
                    D_001AF688.limit--;
                break;
            }
        } else if (pressed & 0x40) {
            if (D_001AFE50.selected == 2) {
                D_001AFB7C = 1;
                func_0A4590(8);
            } else {
                func_0A7C38(&D_001AFE50, pressed);
            }
        } else if (pressed & 0x10) {
            if (D_001AFE50.selected == 0) {
                D_001AFB7C = 1;
                func_0A4590(8);
            } else {
                func_0A7C38(&D_001AFE50, pressed);
            }
        } else {
            func_0A7C38(&D_001AFE50, pressed);
        }
        Enable(&D_001AFE50, D_001AFB7C != 1);
        D_001AFE50.font = func_0A0918(D_0019E0B0);
        if (D_001AF688.mode == 2) {
            D_001AF688.friendly_fire = 1;
            func_0A7F58(&D_001AFE50, 0, 0, 1);
        } else {
            func_0A7F58(&D_001AFE50, 0, 1, 1);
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
            D_001AFB7C = 0;
            D_001AFE50.selected = 0;
            func_0A4590(8);
        } else if (pressed & 0x10) {
            D_001AFB7C = 0;
            D_001AFE50.selected = 2;
            func_0A4590(8);
        }
        break;
    case 3:
        func_0C5B88(2, D_001AFF38, func_10E8A8(0x218), 0);
        if (func_0C5690() == 2) {
            func_0C5968(0);
            D_001AFB7C = D_001AFF3C;
        }
        break;
    }
    if (other & 0x20)
        Next(1);
    else if (other & 0x80)
        Previous(1);
    func_0A0880(D_001AFF10);
}
