/* RAC5 role
 * Symbol: func_0B5210
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001CD685
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0011E0. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_002F48F0 holds the screen number that selects one of the
 *   screen functions, and func_018E18 is called with mode 4 when the button
 *   bit 8 of func_081228 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B5210; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B5210 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_002F48F0;
extern unsigned char D_001CD685;
extern Obj D_001CD6B0, D_001CD6D8;
extern int D_001CD694, D_001CD698;
extern float D_001CD690;

extern void func_080958(void);
extern void func_099710(void);
extern unsigned int func_0812C0(int);
extern void func_0D0090(unsigned int);
extern void func_0D0060(void);
extern void func_0AC298(Obj *);
extern void func_0D1038(unsigned int);
extern void func_0D48B8(void);
extern void func_110730(void);
extern void func_12A7F0(void);
extern void func_129ED8(void);
extern void func_0A2518(unsigned int);
extern void func_0A2508(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_081118(int);
extern int func_081228(int);
extern void func_0C4058(int, int);
extern void func_0BE210(void);
extern void func_0BEFB8(void);
extern void func_0CCBA0(void);
extern void func_0BB0A8(void);
extern void func_0C2F48(void);
extern void func_0B8FD0(void);
extern void func_0B9B50(void);
extern void func_0C95F8(void);
extern void func_0C4C98(void);
extern void func_0CDEA0(void);
extern void func_0CF3F8(void);
extern void func_0CF690(void);
extern void func_0CFA08(void);
extern void func_0B6F28(void);
extern void func_0B8190(void);
extern void func_0BCFB0(void);
extern void func_0BD1F0(void);
extern void func_0BD8C0(void);
extern void func_0BFA40(void);
extern void func_0C3500(void);
extern void func_0BDE48(void);
extern void func_0C2C08(void);
extern void func_0C3688(void);
extern void func_0BD370(void);
extern void func_0C5978(void);
extern void func_0C5AF8(void);
extern void func_0C6318(void);
extern void func_0C7BA8(void);
extern void func_0C83B0(void);
extern void func_0CB5A0(void);
extern void func_0BE370(void);
extern void func_0CFC00(void);
extern void func_0BC540(void);
extern void func_0BA4F0(void);
extern void func_018E18(int, int);
extern void func_019AE0(void);
extern void func_09F878(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0B5DF8(void);
extern void func_027698(void);
extern float func_0011E0(void);

void func_0B5210(void)
{
    unsigned int input;

    if (!D_001CD685) {
        return;
    }

    func_080958();
    func_099710();
    input = func_0812C0(0x6B10);
    func_0D0090(input);
    func_0D0060();
    func_0AC298(&D_001CD6B0);
    func_0AC298(&D_001CD6D8);
    func_0D1038(input);
    func_0D48B8();
    func_110730();
    func_12A7F0();
    func_129ED8();
    func_0A2518(0xFFFFFFFF);
    func_0A2508(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_002F48F0.mode) {
    case 1: {
        char *slot = func_081118(0xB82);
        int mask = func_081228(0x82);

        func_0C4058((int)slot, mask);
        break;
    }
    case 3:
        func_0BE210();
        break;
    case 2:
        func_0BEFB8();
        break;
    case 4:
        func_0CCBA0();
        break;
    case 5:
        func_0BB0A8();
        break;
    case 6:
        func_0C2F48();
        break;
    case 7:
        func_0B8FD0();
        break;
    case 8:
        func_0B9B50();
        break;
    case 9:
    case 18:
        func_0C95F8();
        break;
    case 10:
        func_0C4C98();
        break;
    case 11:
        func_0CDEA0();
        break;
    case 21:
        func_0CF3F8();
        break;
    case 22:
        func_0CF690();
        break;
    case 24:
        func_0CFA08();
        break;
    case 12:
        func_0B6F28();
        break;
    case 20:
        func_0B8190();
        break;
    case 13:
        func_0BCFB0();
        break;
    case 26:
        func_0BD1F0();
        break;
    case 27:
        func_0BD8C0();
        break;
    case 56:
        func_0BFA40();
        break;
    case 34:
        func_0C3500();
        break;
    case 35:
        func_0BDE48();
        break;
    case 38:
        func_0C2C08();
        break;
    case 37:
        func_0C3688();
        break;
    case 28:
        func_0BD370();
        break;
    case 29:
        func_0C5978();
        break;
    case 30:
        func_0C5AF8();
        break;
    case 31:
        func_0C6318();
        break;
    case 32:
        func_0C7BA8();
        break;
    case 33:
        func_0C83B0();
        break;
    case 14:
        func_0CB5A0();
        break;
    case 15:
        func_0BE370();
        break;
    case 19:
        func_0CFC00();
        break;
    case 16:
        func_0BC540();
        break;
    case 17:
        func_0BA4F0();
        break;
    default:
        if (func_081228(0x6B10) & 8) {
            func_018E18(4, 0);
        }
        break;
    }

    func_019AE0();
    if (D_001CD694 != 0 &&
        (D_002F48F0.mode == 0 || D_002F48F0.mode == D_001CD698)) {
        --D_001CD694;
    }

    if (D_001CD694 == 0) {
        func_09F878(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0B5DF8();
    func_027698();
    D_001CD690 = func_0011E0();
}
