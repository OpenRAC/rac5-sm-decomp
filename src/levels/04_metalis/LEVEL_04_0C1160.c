/* RAC5 role
 * Symbol: func_0C1160
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_00215EC5
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0011E0. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_00343230 holds the screen number that selects one of the
 *   screen functions, and func_01A4A8 is called with mode 4 when the button
 *   bit 8 of func_08B220 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C1160; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C1160 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_00343230;
extern unsigned char D_00215EC5;
extern Obj D_00215EF0, D_00215F18;
extern int D_00215ED4, D_00215ED8;
extern float D_00215ED0;

extern void func_08A950(void);
extern void func_0A50A8(void);
extern unsigned int func_08B2B8(int);
extern void func_0DBFE8(unsigned int);
extern void func_0DBFB8(void);
extern void func_0B7FD0(Obj *);
extern void func_0DCF90(unsigned int);
extern void func_0E0810(void);
extern void func_125A30(void);
extern void func_141170(void);
extern void func_140858(void);
extern void func_0ADEF0(unsigned int);
extern void func_0ADEE0(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_08B110(int);
extern int func_08B220(int);
extern void func_0CFFA8(int, int);
extern void func_0CA160(void);
extern void func_0CAF08(void);
extern void func_0D8AF8(void);
extern void func_0C6FF8(void);
extern void func_0CEE98(void);
extern void func_0C4F20(void);
extern void func_0C5AA0(void);
extern void func_0D5550(void);
extern void func_0D0BE8(void);
extern void func_0D9DF8(void);
extern void func_0DB350(void);
extern void func_0DB5E8(void);
extern void func_0DB960(void);
extern void func_0C2E78(void);
extern void func_0C40E0(void);
extern void func_0C8F00(void);
extern void func_0C9140(void);
extern void func_0C9810(void);
extern void func_0CB990(void);
extern void func_0CF450(void);
extern void func_0C9D98(void);
extern void func_0CEB58(void);
extern void func_0CF5D8(void);
extern void func_0C92C0(void);
extern void func_0D18C8(void);
extern void func_0D1A48(void);
extern void func_0D2268(void);
extern void func_0D3AF8(void);
extern void func_0D4300(void);
extern void func_0D74F8(void);
extern void func_0CA2C0(void);
extern void func_0DBB58(void);
extern void func_0C8490(void);
extern void func_0C6440(void);
extern void func_01A4A8(int, int);
extern void func_01B170(void);
extern void func_0AB210(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0C1D48(void);
extern void func_029C00(void);
extern float func_0011E0(void);

void func_0C1160(void)
{
    unsigned int input;

    if (!D_00215EC5) {
        return;
    }

    func_08A950();
    func_0A50A8();
    input = func_08B2B8(0x6B10);
    func_0DBFE8(input);
    func_0DBFB8();
    func_0B7FD0(&D_00215EF0);
    func_0B7FD0(&D_00215F18);
    func_0DCF90(input);
    func_0E0810();
    func_125A30();
    func_141170();
    func_140858();
    func_0ADEF0(0xFFFFFFFF);
    func_0ADEE0(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_00343230.mode) {
    case 1: {
        char *slot = func_08B110(0xB82);
        int mask = func_08B220(0x82);

        func_0CFFA8((int)slot, mask);
        break;
    }
    case 3:
        func_0CA160();
        break;
    case 2:
        func_0CAF08();
        break;
    case 4:
        func_0D8AF8();
        break;
    case 5:
        func_0C6FF8();
        break;
    case 6:
        func_0CEE98();
        break;
    case 7:
        func_0C4F20();
        break;
    case 8:
        func_0C5AA0();
        break;
    case 9:
    case 18:
        func_0D5550();
        break;
    case 10:
        func_0D0BE8();
        break;
    case 11:
        func_0D9DF8();
        break;
    case 21:
        func_0DB350();
        break;
    case 22:
        func_0DB5E8();
        break;
    case 24:
        func_0DB960();
        break;
    case 12:
        func_0C2E78();
        break;
    case 20:
        func_0C40E0();
        break;
    case 13:
        func_0C8F00();
        break;
    case 26:
        func_0C9140();
        break;
    case 27:
        func_0C9810();
        break;
    case 56:
        func_0CB990();
        break;
    case 34:
        func_0CF450();
        break;
    case 35:
        func_0C9D98();
        break;
    case 38:
        func_0CEB58();
        break;
    case 37:
        func_0CF5D8();
        break;
    case 28:
        func_0C92C0();
        break;
    case 29:
        func_0D18C8();
        break;
    case 30:
        func_0D1A48();
        break;
    case 31:
        func_0D2268();
        break;
    case 32:
        func_0D3AF8();
        break;
    case 33:
        func_0D4300();
        break;
    case 14:
        func_0D74F8();
        break;
    case 15:
        func_0CA2C0();
        break;
    case 19:
        func_0DBB58();
        break;
    case 16:
        func_0C8490();
        break;
    case 17:
        func_0C6440();
        break;
    default:
        if (func_08B220(0x6B10) & 8) {
            func_01A4A8(4, 0);
        }
        break;
    }

    func_01B170();
    if (D_00215ED4 != 0 &&
        (D_00343230.mode == 0 || D_00343230.mode == D_00215ED8)) {
        --D_00215ED4;
    }

    if (D_00215ED4 == 0) {
        func_0AB210(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0C1D48();
    func_029C00();
    D_00215ED0 = func_0011E0();
}
