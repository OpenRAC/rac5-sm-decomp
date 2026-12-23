/* RAC5 role
 * Symbol: func_0BB950
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001FCA05
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_00328A30 holds the screen number that selects one of the
 *   screen functions, and func_01A828 is called with mode 4 when the button
 *   bit 8 of func_087F88 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BB950; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BB950 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_00328A30;
extern unsigned char D_001FCA05;
extern Obj D_001FCA30, D_001FCA58;
extern int D_001FCA14, D_001FCA18;
extern float D_001FCA10;

extern void func_0876B8(void);
extern void func_09FE90(void);
extern unsigned int func_088020(int);
extern void func_0D6738(unsigned int);
extern void func_0D6710(void);
extern void func_0B2A20(Obj *);
extern void func_0D76D0(unsigned int);
extern void func_0DAF50(void);
extern void func_11A4C8(void);
extern void func_134CF0(void);
extern void func_1343D8(void);
extern void func_0A8CA0(unsigned int);
extern void func_0A8C90(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_087E78(int);
extern int func_087F88(int);
extern void func_0CA790(int, int);
extern void func_0C4948(void);
extern void func_0C56F0(void);
extern void func_0D3260(void);
extern void func_0C17E0(void);
extern void func_0C9680(void);
extern void func_0BF708(void);
extern void func_0C0288(void);
extern void func_0CFCB8(void);
extern void func_0CB350(void);
extern void func_0D4550(void);
extern void func_0D5AA8(void);
extern void func_0D5D40(void);
extern void func_0D60B8(void);
extern void func_0BD660(void);
extern void func_0BE8C8(void);
extern void func_0C36E8(void);
extern void func_0C3928(void);
extern void func_0C3FF8(void);
extern void func_0C6178(void);
extern void func_0C9C38(void);
extern void func_0C4580(void);
extern void func_0C9340(void);
extern void func_0C9DC0(void);
extern void func_0C3AA8(void);
extern void func_0CC030(void);
extern void func_0CC1B0(void);
extern void func_0CC9D0(void);
extern void func_0CE260(void);
extern void func_0CEA68(void);
extern void func_0D1C60(void);
extern void func_0C4AA8(void);
extern void func_0D62B0(void);
extern void func_0C2C78(void);
extern void func_0C0C28(void);
extern void func_01A828(int, int);
extern void func_01B4F0(void);
extern void func_0A6000(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0BC530(void);
extern void func_02A158(void);
extern float func_0013D8(void);

void func_0BB950(void)
{
    unsigned int input;

    if (!D_001FCA05) {
        return;
    }

    func_0876B8();
    func_09FE90();
    input = func_088020(0x6B10);
    func_0D6738(input);
    func_0D6710();
    func_0B2A20(&D_001FCA30);
    func_0B2A20(&D_001FCA58);
    func_0D76D0(input);
    func_0DAF50();
    func_11A4C8();
    func_134CF0();
    func_1343D8();
    func_0A8CA0(0xFFFFFFFF);
    func_0A8C90(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_00328A30.mode) {
    case 1: {
        char *slot = func_087E78(0xB82);
        int mask = func_087F88(0x82);

        func_0CA790((int)slot, mask);
        break;
    }
    case 3:
        func_0C4948();
        break;
    case 2:
        func_0C56F0();
        break;
    case 4:
        func_0D3260();
        break;
    case 5:
        func_0C17E0();
        break;
    case 6:
        func_0C9680();
        break;
    case 7:
        func_0BF708();
        break;
    case 8:
        func_0C0288();
        break;
    case 9:
    case 18:
        func_0CFCB8();
        break;
    case 10:
        func_0CB350();
        break;
    case 11:
        func_0D4550();
        break;
    case 21:
        func_0D5AA8();
        break;
    case 22:
        func_0D5D40();
        break;
    case 24:
        func_0D60B8();
        break;
    case 12:
        func_0BD660();
        break;
    case 20:
        func_0BE8C8();
        break;
    case 13:
        func_0C36E8();
        break;
    case 26:
        func_0C3928();
        break;
    case 27:
        func_0C3FF8();
        break;
    case 56:
        func_0C6178();
        break;
    case 34:
        func_0C9C38();
        break;
    case 35:
        func_0C4580();
        break;
    case 38:
        func_0C9340();
        break;
    case 37:
        func_0C9DC0();
        break;
    case 28:
        func_0C3AA8();
        break;
    case 29:
        func_0CC030();
        break;
    case 30:
        func_0CC1B0();
        break;
    case 31:
        func_0CC9D0();
        break;
    case 32:
        func_0CE260();
        break;
    case 33:
        func_0CEA68();
        break;
    case 14:
        func_0D1C60();
        break;
    case 15:
        func_0C4AA8();
        break;
    case 19:
        func_0D62B0();
        break;
    case 16:
        func_0C2C78();
        break;
    case 17:
        func_0C0C28();
        break;
    default:
        if (func_087F88(0x6B10) & 8) {
            func_01A828(4, 0);
        }
        break;
    }

    func_01B4F0();
    if (D_001FCA14 != 0 &&
        (D_00328A30.mode == 0 || D_00328A30.mode == D_001FCA18)) {
        --D_001FCA14;
    }

    if (D_001FCA14 == 0) {
        func_0A6000(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0BC530();
    func_02A158();
    D_001FCA10 = func_0013D8();
}
