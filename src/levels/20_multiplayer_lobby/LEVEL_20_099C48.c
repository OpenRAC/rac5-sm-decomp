/* RAC5 role
 * Symbol: func_099C48
 * Name: UpdateControlsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Controls
 * Confidence: high
 * Behavior: Runs one frame of the controls menu. It reads the newly pressed
 *   buttons through func_067270; one mask leaves to state 4 and another opens
 *   page 6, both after two menu sounds. On row 0 left and right switch between
 *   the two players. On the other rows the same buttons change the selected
 *   setting: the sign of the horizontal or vertical factor of the player, a
 *   three-way mode, a toggle, a flag bit or the option shared by the record
 *   and the configuration, with a sound when something changed. Any other
 *   input goes to the row navigation func_092C28. It then refreshes the menu
 *   color, rebuilds the rows and runs the three common draw steps.
 * Evidence: func_09A150 builds the rows of the same menu from D_00104194,
 *   D_00104198 and the player index D_0010F220, and func_092C28 moves the
 *   selection of D_0010F178. func_08F6B0 is the menu sound with the index 11
 *   for a change. Which physical buttons the masks 8, 0x1000, 0x80 and 0x4020
 *   stand for is not established here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x099C48; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x099C48 */
struct Obj {
    char pad00[4];
    int f04;
    int selection;
    char pad0C[8];
    int f14;
    char pad18[4];
    int color;
    char pad20[0x48];
    int f68;
};

struct ControlsConfig {
    char pad00[8];
    int flags;
    char pad0C[0x18];
    int mode;
    float first_horizontal;
    float first_vertical;
    float second_horizontal;
    float second_vertical;
    unsigned int f38;
    char pad3C[8];
    int f44;
};

struct ControlsRecord {
    char pad00[0x50];
    int f50;
};

struct ConfigSlot {
    struct ControlsConfig *value;
};

struct RecordSlot {
    struct ControlsRecord *value;
};

extern struct Obj D_0010F178;
extern int D_0010F220;
extern struct ConfigSlot D_00104194;
extern struct RecordSlot D_00104198;
extern char D_0010D190[];

extern unsigned int func_096550(void);
extern unsigned int func_067270(int first, int second);
extern int func_08F6B0(int index);
extern void func_016950(int state, int arg);
extern int func_096438(int mode);
extern int func_092C28(struct Obj *menu, int buttons);
extern int func_08BB18(char *color);
extern void func_09A150(void);
extern void func_022550(void);
extern void func_022288(void);
extern void func_0225E8(void);

static inline void Next(int *v, int max)
{
    (*v)++;
    if (*v > max)
        *v = 0;
}

static inline void Previous(int *v, int max)
{
    (*v)--;
    if (*v < 0)
        *v = max;
}

void func_099C48(void)
{
    unsigned int buttons = func_067270(0x6B10, func_096550());

    if (buttons & 8) {
        func_08F6B0(0);
        func_08F6B0(7);
        func_016950(4, 0);
    } else if (buttons & 0x1000) {
        func_08F6B0(0);
        func_08F6B0(7);
        func_096438(6);
    } else if (D_0010F178.selection == 0) {
        if (buttons & 0x40A0) {
            if (buttons & 0x80) {
                func_08F6B0(11);
                Previous(&D_0010F220, 1);
            } else if (buttons & 0x4020) {
                func_08F6B0(11);
                Next(&D_0010F220, 1);
            }
        } else {
            goto navigate;
        }
    } else if (buttons & 0x40A0) {
        int changed = 1;

        switch (D_0010F178.selection) {
        case 2:
            if (D_0010F220 == 0)
                D_00104194.value->first_vertical = -D_00104194.value->first_vertical;
            else
                D_00104194.value->second_vertical = -D_00104194.value->second_vertical;
            break;
        case 1:
            if (D_0010F220 == 0)
                D_00104194.value->first_horizontal = -D_00104194.value->first_horizontal;
            else
                D_00104194.value->second_horizontal = -D_00104194.value->second_horizontal;
            break;
        case 4:
            D_00104194.value->f38 = 1 - D_00104194.value->f38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_00104194.value->mode++;
                if (D_00104194.value->mode >= 3)
                    D_00104194.value->mode = 0;
            } else if (buttons & 0x80) {
                D_00104194.value->mode--;
                if (D_00104194.value->mode < 0)
                    D_00104194.value->mode = 2;
            }
            break;
        case 5:
            D_00104194.value->flags ^= 1;
            break;
        case 6:
            if (D_00104198.value->f50 != 0) {
                D_00104198.value->f50 = 0;
                D_00104194.value->f44 = 0;
            } else {
                D_00104198.value->f50 = 1;
                D_00104194.value->f44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed)
            func_08F6B0(11);
    } else {
navigate:
        func_092C28(&D_0010F178, buttons);
    }

    D_0010F178.color = func_08BB18(D_0010D190);
    func_09A150();
    func_022550();
    func_022288();
    func_0225E8();
}
