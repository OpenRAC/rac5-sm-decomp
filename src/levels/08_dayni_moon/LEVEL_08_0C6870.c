/* RAC5 role
 * Symbol: func_0C6870
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_002458C5
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_00377CB0 holds the screen number that selects one of the
 *   screen functions, and func_01B1A0 is called with mode 4 when the button
 *   bit 8 of func_08FFD8 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C6870; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C6870 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_00377CB0;
extern unsigned char D_002458C5;
extern Obj D_002458F0, D_00245918;
extern int D_002458D4, D_002458D8;
extern float D_002458D0;

extern void func_08F708(void);
extern void func_0AA790(void);
extern unsigned int func_090070(int);
extern void func_0E16F8(unsigned int);
extern void func_0E16C8(void);
extern void func_0BD6B8(Obj *);
extern void func_0E26A0(unsigned int);
extern void func_0E5F20(void);
extern void func_12AC68(void);
extern void func_146228(void);
extern void func_145910(void);
extern void func_0B35D8(unsigned int);
extern void func_0B35C8(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_08FEC8(int);
extern int func_08FFD8(int);
extern void func_0D56B8(int, int);
extern void func_0CF870(void);
extern void func_0D0618(void);
extern void func_0DE208(void);
extern void func_0CC708(void);
extern void func_0D45A8(void);
extern void func_0CA630(void);
extern void func_0CB1B0(void);
extern void func_0DAC60(void);
extern void func_0D62F8(void);
extern void func_0DF508(void);
extern void func_0E0A60(void);
extern void func_0E0CF8(void);
extern void func_0E1070(void);
extern void func_0C8588(void);
extern void func_0C97F0(void);
extern void func_0CE610(void);
extern void func_0CE850(void);
extern void func_0CEF20(void);
extern void func_0D10A0(void);
extern void func_0D4B60(void);
extern void func_0CF4A8(void);
extern void func_0D4268(void);
extern void func_0D4CE8(void);
extern void func_0CE9D0(void);
extern void func_0D6FD8(void);
extern void func_0D7158(void);
extern void func_0D7978(void);
extern void func_0D9208(void);
extern void func_0D9A10(void);
extern void func_0DCC08(void);
extern void func_0CF9D0(void);
extern void func_0E1268(void);
extern void func_0CDBA0(void);
extern void func_0CBB50(void);
extern void func_01B1A0(int, int);
extern void func_01BE68(void);
extern void func_0B08F8(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0C7458(void);
extern void func_02A6D0(void);
extern float func_0013D8(void);

void func_0C6870(void)
{
    unsigned int input;

    if (!D_002458C5) {
        return;
    }

    func_08F708();
    func_0AA790();
    input = func_090070(0x6B10);
    func_0E16F8(input);
    func_0E16C8();
    func_0BD6B8(&D_002458F0);
    func_0BD6B8(&D_00245918);
    func_0E26A0(input);
    func_0E5F20();
    func_12AC68();
    func_146228();
    func_145910();
    func_0B35D8(0xFFFFFFFF);
    func_0B35C8(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_00377CB0.mode) {
    case 1: {
        char *slot = func_08FEC8(0xB82);
        int mask = func_08FFD8(0x82);

        func_0D56B8((int)slot, mask);
        break;
    }
    case 3:
        func_0CF870();
        break;
    case 2:
        func_0D0618();
        break;
    case 4:
        func_0DE208();
        break;
    case 5:
        func_0CC708();
        break;
    case 6:
        func_0D45A8();
        break;
    case 7:
        func_0CA630();
        break;
    case 8:
        func_0CB1B0();
        break;
    case 9:
    case 18:
        func_0DAC60();
        break;
    case 10:
        func_0D62F8();
        break;
    case 11:
        func_0DF508();
        break;
    case 21:
        func_0E0A60();
        break;
    case 22:
        func_0E0CF8();
        break;
    case 24:
        func_0E1070();
        break;
    case 12:
        func_0C8588();
        break;
    case 20:
        func_0C97F0();
        break;
    case 13:
        func_0CE610();
        break;
    case 26:
        func_0CE850();
        break;
    case 27:
        func_0CEF20();
        break;
    case 56:
        func_0D10A0();
        break;
    case 34:
        func_0D4B60();
        break;
    case 35:
        func_0CF4A8();
        break;
    case 38:
        func_0D4268();
        break;
    case 37:
        func_0D4CE8();
        break;
    case 28:
        func_0CE9D0();
        break;
    case 29:
        func_0D6FD8();
        break;
    case 30:
        func_0D7158();
        break;
    case 31:
        func_0D7978();
        break;
    case 32:
        func_0D9208();
        break;
    case 33:
        func_0D9A10();
        break;
    case 14:
        func_0DCC08();
        break;
    case 15:
        func_0CF9D0();
        break;
    case 19:
        func_0E1268();
        break;
    case 16:
        func_0CDBA0();
        break;
    case 17:
        func_0CBB50();
        break;
    default:
        if (func_08FFD8(0x6B10) & 8) {
            func_01B1A0(4, 0);
        }
        break;
    }

    func_01BE68();
    if (D_002458D4 != 0 &&
        (D_00377CB0.mode == 0 || D_00377CB0.mode == D_002458D8)) {
        --D_002458D4;
    }

    if (D_002458D4 == 0) {
        func_0B08F8(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0C7458();
    func_02A6D0();
    D_002458D0 = func_0013D8();
}
