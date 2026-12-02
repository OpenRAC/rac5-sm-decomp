/* LEVEL_16:0x0AF718. Handles the multiplayer controls menu for one frame. */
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

extern struct Obj D_001ACA98;
extern int D_001ACB40;
extern struct ControlsConfig *D_001A1AB4;
extern struct ControlsRecord *D_001A1AB8;
extern char D_001AAAB0[];

extern unsigned int func_0AC020(void);
extern unsigned int func_079600(int first, int second);
extern int func_0A50B0(int index);
extern void func_018B98(int state, int arg);
extern int func_0ABF08(int mode);
extern int func_0A86F8(struct Obj *menu, int buttons);
extern int func_0A1420(char *color);
extern void func_0AFC20(void);
extern void func_025A30(void);
extern void func_025710(void);
extern void func_025AC8(void);

void func_0AF718(void)
{
    unsigned int buttons = func_079600(0x6B10, func_0AC020());

    if (buttons & 8) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_018B98(4, 0);
    } else if (buttons & 0x1000) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_0ABF08(6);
    } else if (D_001ACA98.selection == 0) {
        if (buttons & 0x40A0) {
            if (buttons & 0x80) {
                func_0A50B0(11);
                D_001ACB40--;
                if (D_001ACB40 < 0)
                    D_001ACB40 = 1;
            } else if (buttons & 0x4020) {
                func_0A50B0(11);
                D_001ACB40++;
                if (D_001ACB40 > 1)
                    D_001ACB40 = 0;
            }
        } else {
            goto navigate;
        }
    } else if (buttons & 0x40A0) {
        int changed = 1;

        switch (D_001ACA98.selection) {
        case 2:
            if (D_001ACB40 == 0)
                D_001A1AB4->first_vertical = -D_001A1AB4->first_vertical;
            else
                D_001A1AB4->second_vertical = -D_001A1AB4->second_vertical;
            break;
        case 1:
            if (D_001ACB40 == 0)
                D_001A1AB4->first_horizontal = -D_001A1AB4->first_horizontal;
            else
                D_001A1AB4->second_horizontal = -D_001A1AB4->second_horizontal;
            break;
        case 4:
            D_001A1AB4->f38 = 1 - D_001A1AB4->f38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001A1AB4->mode++;
                if (D_001A1AB4->mode >= 3)
                    D_001A1AB4->mode = 0;
            } else if (buttons & 0x80) {
                D_001A1AB4->mode--;
                if (D_001A1AB4->mode < 0)
                    D_001A1AB4->mode = 2;
            }
            break;
        case 5:
            D_001A1AB4->flags ^= 1;
            break;
        case 6:
            if (D_001A1AB8->f50 != 0) {
                D_001A1AB8->f50 = 0;
                D_001A1AB4->f44 = 0;
            } else {
                D_001A1AB8->f50 = 1;
                D_001A1AB4->f44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed)
            func_0A50B0(11);
    } else {
navigate:
        func_0A86F8(&D_001ACA98, buttons);
    }

    D_001ACA98.color = func_0A1420(D_001AAAB0);
    func_0AFC20();
    func_025A30();
    func_025710();
    func_025AC8();
}

/*
 * The pinned GNU EE compiler and SN linker emit 716 of 736 text bytes.
 * With local role bindings, 135 text words differ at each of the five USA
 * placements. The first difference is a branch displacement at offset 0x4C.
 * The generated table has six entries and all six linked words differ.
 * Recover the source form that reloads the setting after each update in
 * case 3 and preserves the record-to-config store order in case 6.
 */
