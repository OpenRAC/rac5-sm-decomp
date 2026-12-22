/* RAC5 role
 * Symbol: func_0AEFF0
 * Name: UpdateControlsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Controls
 * Confidence: high
 * Behavior: Runs one frame of the controls menu. It reads the newly pressed
 *   buttons through func_079AE8; one mask leaves to state 4 and another opens
 *   page 6, both after two menu sounds. On row 0 left and right switch between
 *   the two players. On the other rows the same buttons change the selected
 *   setting: the sign of the horizontal or vertical factor of the player, a
 *   three-way mode, a toggle, a flag bit or the option shared by the record
 *   and the configuration, with a sound when something changed. Any other
 *   input goes to the row navigation func_0A7FD0. It then refreshes the menu
 *   color, rebuilds the rows and runs the three common draw steps.
 * Evidence: func_0AF4F8 builds the rows of the same menu from D_001A2C34,
 *   D_001A2C38 and the player index D_001ADCC0, and func_0A7FD0 moves the
 *   selection of D_001ADC18. func_0A4928 is the menu sound with the index 11
 *   for a change. Which physical buttons the masks 8, 0x1000, 0x80 and 0x4020
 *   stand for is not established here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AEFF0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AEFF0 */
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

extern struct Obj D_001ADC18;
extern int D_001ADCC0;
extern struct ConfigSlot D_001A2C34;
extern struct RecordSlot D_001A2C38;
extern char D_001ABC30[];

extern unsigned int func_0AB8F8(void);
extern unsigned int func_079AE8(int first, int second);
extern int func_0A4928(int index);
extern void func_018898(int state, int arg);
extern int func_0AB7E0(int mode);
extern int func_0A7FD0(struct Obj *menu, int buttons);
extern int func_0A0CB0(char *color);
extern void func_0AF4F8(void);
extern void func_0255D8(void);
extern void func_0252B8(void);
extern void func_025670(void);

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

void func_0AEFF0(void)
{
    unsigned int buttons = func_079AE8(0x6B10, func_0AB8F8());

    if (buttons & 8) {
        func_0A4928(0);
        func_0A4928(7);
        func_018898(4, 0);
    } else if (buttons & 0x1000) {
        func_0A4928(0);
        func_0A4928(7);
        func_0AB7E0(6);
    } else if (D_001ADC18.selection == 0) {
        if (buttons & 0x40A0) {
            if (buttons & 0x80) {
                func_0A4928(11);
                Previous(&D_001ADCC0, 1);
            } else if (buttons & 0x4020) {
                func_0A4928(11);
                Next(&D_001ADCC0, 1);
            }
        } else {
            goto navigate;
        }
    } else if (buttons & 0x40A0) {
        int changed = 1;

        switch (D_001ADC18.selection) {
        case 2:
            if (D_001ADCC0 == 0)
                D_001A2C34.value->first_vertical = -D_001A2C34.value->first_vertical;
            else
                D_001A2C34.value->second_vertical = -D_001A2C34.value->second_vertical;
            break;
        case 1:
            if (D_001ADCC0 == 0)
                D_001A2C34.value->first_horizontal = -D_001A2C34.value->first_horizontal;
            else
                D_001A2C34.value->second_horizontal = -D_001A2C34.value->second_horizontal;
            break;
        case 4:
            D_001A2C34.value->f38 = 1 - D_001A2C34.value->f38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001A2C34.value->mode++;
                if (D_001A2C34.value->mode >= 3)
                    D_001A2C34.value->mode = 0;
            } else if (buttons & 0x80) {
                D_001A2C34.value->mode--;
                if (D_001A2C34.value->mode < 0)
                    D_001A2C34.value->mode = 2;
            }
            break;
        case 5:
            D_001A2C34.value->flags ^= 1;
            break;
        case 6:
            if (D_001A2C38.value->f50 != 0) {
                D_001A2C38.value->f50 = 0;
                D_001A2C34.value->f44 = 0;
            } else {
                D_001A2C38.value->f50 = 1;
                D_001A2C34.value->f44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed)
            func_0A4928(11);
    } else {
navigate:
        func_0A7FD0(&D_001ADC18, buttons);
    }

    D_001ADC18.color = func_0A0CB0(D_001ABC30);
    func_0AF4F8();
    func_0255D8();
    func_0252B8();
    func_025670();
}
