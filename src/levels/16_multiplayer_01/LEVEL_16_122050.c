/* RAC5 role
 * Symbol: func_122050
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
 * Evidence: func_0795B8(0x6B10) is read after func_079398(1) and before
 *   func_079398(0), one mask of pressed buttons per player. func_0C6648 draws
 *   a message with up to two options whose texts come from func_10F330,
 *   func_0C6150 returns the answer. D_001BC858 is a menu with its selected
 *   line at 0x08, D_001BC090 holds the three rule values, the two floats at
 *   0x8 of D_001BC908 are timers that must be zero before func_122D20 or
 *   func_122EB0 may change a player's choice. The names of the rules are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x122050; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x122050 */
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

extern char D_001AAAB0[];
extern Rules D_001BC090;
extern unsigned int D_001BC584;
extern unsigned int D_001BC588;
extern Menu D_001BC858;
extern Players D_001BC908;
extern char D_001BC918[];
extern char *D_001BC940;
extern unsigned int D_001BC944;
extern unsigned char MCP_BypassBootMoviesOnComingBack;

extern int func_018C18(int a0, int a1);
extern void func_079398(int index);
extern unsigned int func_0795B8(int value);
extern void func_0A1388(char *text);
extern int func_0A1420(char *text);
extern int func_0A50B0(int index);
extern int func_0A86F8(Menu *menu, int buttons);
extern int func_0A8A18(Menu *menu, unsigned int index, int first, int second);
extern int func_0ABF08(int a0);
extern int func_0C6150(void);
extern void func_0C6428(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10F330(int key);
extern int func_121FF8(int a0);
extern void func_122D20(unsigned int player);
extern void func_122EB0(unsigned int player);

static __inline__ void Enable(Menu *menu, int enabled)
{
    if (menu != 0)
        menu->disabled = enabled ^ 1;
}

static __inline__ void AskToLeave(void)
{
    func_0A50B0(0);
    D_001BC588 = D_001BC584;
    D_001BC584 = 2;
}

static __inline__ void Start(void)
{
    if (func_121FF8(D_001BC908.id[0]) && func_121FF8(D_001BC908.id[1])) {
        func_0ABF08(0x34);
    } else {
        D_001BC940 = func_10F330(0x6C4);
        func_0C6648(2, D_001BC940, func_10F330(0x218), 0);
        D_001BC944 = D_001BC584;
        D_001BC584 = 3;
    }
}

static __inline__ void Next(unsigned int player)
{
    if (D_001BC908.wait[player] == 0.0f) {
        func_0A50B0(11);
        func_122D20(player);
    }
}

static __inline__ void Previous(unsigned int player)
{
    if (D_001BC908.wait[player] == 0.0f) {
        func_0A50B0(11);
        func_122EB0(player);
    }
}

void func_122050(void)
{
    unsigned int pressed;
    unsigned int other;

    pressed = func_0795B8(0x6B10);
    func_079398(1);
    other = func_0795B8(0x6B10);
    func_079398(0);
    switch (D_001BC584) {
    case 2: {
        const char *text = func_10F330(0x214);
        const char *yes = func_10F330(0x30A);
        int answer;

        func_0C6648(3, text, yes, func_10F330(0x218));
        answer = func_0C6150();
        if (answer != 0) {
            func_0C6428(0);
            if (answer == 1) {
                MCP_BypassBootMoviesOnComingBack = 1;
                func_018C18(0, 1);
            } else if (answer == 2) {
                D_001BC584 = D_001BC588;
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
            switch (D_001BC858.selected) {
            case 0:
                func_0A50B0(11);
                if (D_001BC090.friendly_fire == 1)
                    D_001BC090.friendly_fire = 0;
                else
                    D_001BC090.friendly_fire++;
                break;
            case 1:
                func_0A50B0(11);
                if (D_001BC090.mode == 2)
                    D_001BC090.mode = 0;
                else
                    D_001BC090.mode++;
                if (D_001BC090.mode == 1)
                    D_001BC090.mode = 2;
                break;
            case 2:
                func_0A50B0(11);
                if (D_001BC090.limit == 3)
                    D_001BC090.limit = 0;
                else
                    D_001BC090.limit++;
                break;
            }
        } else if (pressed & 0x80) {
            switch (D_001BC858.selected) {
            case 0:
                func_0A50B0(11);
                if (D_001BC090.friendly_fire == 0)
                    D_001BC090.friendly_fire = 1;
                else
                    D_001BC090.friendly_fire--;
                break;
            case 1:
                func_0A50B0(11);
                if (D_001BC090.mode == 0)
                    D_001BC090.mode = 2;
                else
                    D_001BC090.mode--;
                if (D_001BC090.mode == 1)
                    D_001BC090.mode = 0;
                break;
            case 2:
                func_0A50B0(11);
                if (D_001BC090.limit == 0)
                    D_001BC090.limit = 3;
                else
                    D_001BC090.limit--;
                break;
            }
        } else if (pressed & 0x40) {
            if (D_001BC858.selected == 2) {
                D_001BC584 = 1;
                func_0A50B0(8);
            } else {
                func_0A86F8(&D_001BC858, pressed);
            }
        } else if (pressed & 0x10) {
            if (D_001BC858.selected == 0) {
                D_001BC584 = 1;
                func_0A50B0(8);
            } else {
                func_0A86F8(&D_001BC858, pressed);
            }
        } else {
            func_0A86F8(&D_001BC858, pressed);
        }
        Enable(&D_001BC858, D_001BC584 != 1);
        D_001BC858.font = func_0A1420(D_001AAAB0);
        if (D_001BC090.mode == 2) {
            D_001BC090.friendly_fire = 1;
            func_0A8A18(&D_001BC858, 0, 0, 1);
        } else {
            func_0A8A18(&D_001BC858, 0, 1, 1);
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
            D_001BC584 = 0;
            D_001BC858.selected = 0;
            func_0A50B0(8);
        } else if (pressed & 0x10) {
            D_001BC584 = 0;
            D_001BC858.selected = 2;
            func_0A50B0(8);
        }
        break;
    case 3:
        func_0C6648(2, D_001BC940, func_10F330(0x218), 0);
        if (func_0C6150() == 2) {
            func_0C6428(0);
            D_001BC584 = D_001BC944;
        }
        break;
    }
    if (other & 0x20)
        Next(1);
    else if (other & 0x80)
        Previous(1);
    func_0A1388(D_001BC918);
}
