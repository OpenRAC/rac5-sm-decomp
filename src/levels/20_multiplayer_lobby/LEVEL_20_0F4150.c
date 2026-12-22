/* RAC5 role
 * Symbol: func_0F4150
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
 * Evidence: func_067228(0x6B10) is read after func_067008(1) and before
 *   func_067008(0), one mask of pressed buttons per player. func_0B0B78 draws
 *   a message with up to two options whose texts come from func_0E2118,
 *   func_0B0680 returns the answer. D_0011EEF8 is a menu with its selected
 *   line at 0x08, D_0011E730 holds the three rule values, the two floats at
 *   0x8 of D_0011EFA8 are timers that must be zero before func_0F4E20 or
 *   func_0F4FB0 may change a player's choice. The names of the rules are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F4150; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F4150 */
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

extern char D_0010D190[];
extern Rules D_0011E730;
extern unsigned int D_0011EC24;
extern unsigned int D_0011EC28;
extern Menu D_0011EEF8;
extern Players D_0011EFA8;
extern char D_0011EFB8[];
extern char *D_0011EFE0;
extern unsigned int D_0011EFE4;
extern unsigned char MCP_BypassBootMoviesOnComingBack;

extern int func_0169D0(int a0, int a1);
extern void func_067008(int index);
extern unsigned int func_067228(int value);
extern void func_08BA80(char *text);
extern int func_08BB18(char *text);
extern int func_08F6B0(int index);
extern int func_092C28(Menu *menu, int buttons);
extern int func_092F48(Menu *menu, unsigned int index, int first, int second);
extern int func_096438(int a0);
extern int func_0B0680(void);
extern void func_0B0958(int a0);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_0E2118(int key);
extern int func_0F40F8(int a0);
extern void func_0F4E20(unsigned int player);
extern void func_0F4FB0(unsigned int player);

static __inline__ void Enable(Menu *menu, int enabled)
{
    if (menu != 0)
        menu->disabled = enabled ^ 1;
}

static __inline__ void AskToLeave(void)
{
    func_08F6B0(0);
    D_0011EC28 = D_0011EC24;
    D_0011EC24 = 2;
}

static __inline__ void Start(void)
{
    if (func_0F40F8(D_0011EFA8.id[0]) && func_0F40F8(D_0011EFA8.id[1])) {
        func_096438(0x34);
    } else {
        D_0011EFE0 = func_0E2118(0x6C4);
        func_0B0B78(2, D_0011EFE0, func_0E2118(0x218), 0);
        D_0011EFE4 = D_0011EC24;
        D_0011EC24 = 3;
    }
}

static __inline__ void Next(unsigned int player)
{
    if (D_0011EFA8.wait[player] == 0.0f) {
        func_08F6B0(11);
        func_0F4E20(player);
    }
}

static __inline__ void Previous(unsigned int player)
{
    if (D_0011EFA8.wait[player] == 0.0f) {
        func_08F6B0(11);
        func_0F4FB0(player);
    }
}

void func_0F4150(void)
{
    unsigned int pressed;
    unsigned int other;

    pressed = func_067228(0x6B10);
    func_067008(1);
    other = func_067228(0x6B10);
    func_067008(0);
    switch (D_0011EC24) {
    case 2: {
        const char *text = func_0E2118(0x214);
        const char *yes = func_0E2118(0x30A);
        int answer;

        func_0B0B78(3, text, yes, func_0E2118(0x218));
        answer = func_0B0680();
        if (answer != 0) {
            func_0B0958(0);
            if (answer == 1) {
                MCP_BypassBootMoviesOnComingBack = 1;
                func_0169D0(0, 1);
            } else if (answer == 2) {
                D_0011EC24 = D_0011EC28;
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
            switch (D_0011EEF8.selected) {
            case 0:
                func_08F6B0(11);
                if (D_0011E730.friendly_fire == 1)
                    D_0011E730.friendly_fire = 0;
                else
                    D_0011E730.friendly_fire++;
                break;
            case 1:
                func_08F6B0(11);
                if (D_0011E730.mode == 2)
                    D_0011E730.mode = 0;
                else
                    D_0011E730.mode++;
                if (D_0011E730.mode == 1)
                    D_0011E730.mode = 2;
                break;
            case 2:
                func_08F6B0(11);
                if (D_0011E730.limit == 3)
                    D_0011E730.limit = 0;
                else
                    D_0011E730.limit++;
                break;
            }
        } else if (pressed & 0x80) {
            switch (D_0011EEF8.selected) {
            case 0:
                func_08F6B0(11);
                if (D_0011E730.friendly_fire == 0)
                    D_0011E730.friendly_fire = 1;
                else
                    D_0011E730.friendly_fire--;
                break;
            case 1:
                func_08F6B0(11);
                if (D_0011E730.mode == 0)
                    D_0011E730.mode = 2;
                else
                    D_0011E730.mode--;
                if (D_0011E730.mode == 1)
                    D_0011E730.mode = 0;
                break;
            case 2:
                func_08F6B0(11);
                if (D_0011E730.limit == 0)
                    D_0011E730.limit = 3;
                else
                    D_0011E730.limit--;
                break;
            }
        } else if (pressed & 0x40) {
            if (D_0011EEF8.selected == 2) {
                D_0011EC24 = 1;
                func_08F6B0(8);
            } else {
                func_092C28(&D_0011EEF8, pressed);
            }
        } else if (pressed & 0x10) {
            if (D_0011EEF8.selected == 0) {
                D_0011EC24 = 1;
                func_08F6B0(8);
            } else {
                func_092C28(&D_0011EEF8, pressed);
            }
        } else {
            func_092C28(&D_0011EEF8, pressed);
        }
        Enable(&D_0011EEF8, D_0011EC24 != 1);
        D_0011EEF8.font = func_08BB18(D_0010D190);
        if (D_0011E730.mode == 2) {
            D_0011E730.friendly_fire = 1;
            func_092F48(&D_0011EEF8, 0, 0, 1);
        } else {
            func_092F48(&D_0011EEF8, 0, 1, 1);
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
            D_0011EC24 = 0;
            D_0011EEF8.selected = 0;
            func_08F6B0(8);
        } else if (pressed & 0x10) {
            D_0011EC24 = 0;
            D_0011EEF8.selected = 2;
            func_08F6B0(8);
        }
        break;
    case 3:
        func_0B0B78(2, D_0011EFE0, func_0E2118(0x218), 0);
        if (func_0B0680() == 2) {
            func_0B0958(0);
            D_0011EC24 = D_0011EFE4;
        }
        break;
    }
    if (other & 0x20)
        Next(1);
    else if (other & 0x80)
        Previous(1);
    func_08BA80(D_0011EFB8);
}
