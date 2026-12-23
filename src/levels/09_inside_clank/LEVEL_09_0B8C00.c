/* RAC5 role
 * Symbol: func_0B8C00
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001E6805
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_003101B0 holds the screen number that selects one of the
 *   screen functions, and func_019C18 is called with mode 4 when the button
 *   bit 8 of func_084940 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B8C00; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B8C00 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_003101B0;
extern unsigned char D_001E6805;
extern Obj D_001E6830, D_001E6858;
extern int D_001E6814, D_001E6818;
extern float D_001E6810;

extern void func_084070(void);
extern void func_09D148(void);
extern unsigned int func_0849D8(int);
extern void func_0D39E8(unsigned int);
extern void func_0D39C0(void);
extern void func_0AFCD0(Obj *);
extern void func_0D4980(unsigned int);
extern void func_0D8200(void);
extern void func_1138B8(void);
extern void func_12DC88(void);
extern void func_12D370(void);
extern void func_0A5F50(unsigned int);
extern void func_0A5F40(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_084830(int);
extern int func_084940(int);
extern void func_0C7A40(int, int);
extern void func_0C1BF8(void);
extern void func_0C29A0(void);
extern void func_0D0510(void);
extern void func_0BEA90(void);
extern void func_0C6930(void);
extern void func_0BC9B8(void);
extern void func_0BD538(void);
extern void func_0CCF68(void);
extern void func_0C8600(void);
extern void func_0D1800(void);
extern void func_0D2D58(void);
extern void func_0D2FF0(void);
extern void func_0D3368(void);
extern void func_0BA910(void);
extern void func_0BBB78(void);
extern void func_0C0998(void);
extern void func_0C0BD8(void);
extern void func_0C12A8(void);
extern void func_0C3428(void);
extern void func_0C6EE8(void);
extern void func_0C1830(void);
extern void func_0C65F0(void);
extern void func_0C7070(void);
extern void func_0C0D58(void);
extern void func_0C92E0(void);
extern void func_0C9460(void);
extern void func_0C9C80(void);
extern void func_0CB510(void);
extern void func_0CBD18(void);
extern void func_0CEF10(void);
extern void func_0C1D58(void);
extern void func_0D3560(void);
extern void func_0BFF28(void);
extern void func_0BDED8(void);
extern void func_019C18(int, int);
extern void func_01A8E0(void);
extern void func_0A32B0(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0B97E0(void);
extern void func_028FC0(void);
extern float func_0013D8(void);

void func_0B8C00(void)
{
    unsigned int input;

    if (!D_001E6805) {
        return;
    }

    func_084070();
    func_09D148();
    input = func_0849D8(0x6B10);
    func_0D39E8(input);
    func_0D39C0();
    func_0AFCD0(&D_001E6830);
    func_0AFCD0(&D_001E6858);
    func_0D4980(input);
    func_0D8200();
    func_1138B8();
    func_12DC88();
    func_12D370();
    func_0A5F50(0xFFFFFFFF);
    func_0A5F40(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_003101B0.mode) {
    case 1: {
        char *slot = func_084830(0xB82);
        int mask = func_084940(0x82);

        func_0C7A40((int)slot, mask);
        break;
    }
    case 3:
        func_0C1BF8();
        break;
    case 2:
        func_0C29A0();
        break;
    case 4:
        func_0D0510();
        break;
    case 5:
        func_0BEA90();
        break;
    case 6:
        func_0C6930();
        break;
    case 7:
        func_0BC9B8();
        break;
    case 8:
        func_0BD538();
        break;
    case 9:
    case 18:
        func_0CCF68();
        break;
    case 10:
        func_0C8600();
        break;
    case 11:
        func_0D1800();
        break;
    case 21:
        func_0D2D58();
        break;
    case 22:
        func_0D2FF0();
        break;
    case 24:
        func_0D3368();
        break;
    case 12:
        func_0BA910();
        break;
    case 20:
        func_0BBB78();
        break;
    case 13:
        func_0C0998();
        break;
    case 26:
        func_0C0BD8();
        break;
    case 27:
        func_0C12A8();
        break;
    case 56:
        func_0C3428();
        break;
    case 34:
        func_0C6EE8();
        break;
    case 35:
        func_0C1830();
        break;
    case 38:
        func_0C65F0();
        break;
    case 37:
        func_0C7070();
        break;
    case 28:
        func_0C0D58();
        break;
    case 29:
        func_0C92E0();
        break;
    case 30:
        func_0C9460();
        break;
    case 31:
        func_0C9C80();
        break;
    case 32:
        func_0CB510();
        break;
    case 33:
        func_0CBD18();
        break;
    case 14:
        func_0CEF10();
        break;
    case 15:
        func_0C1D58();
        break;
    case 19:
        func_0D3560();
        break;
    case 16:
        func_0BFF28();
        break;
    case 17:
        func_0BDED8();
        break;
    default:
        if (func_084940(0x6B10) & 8) {
            func_019C18(4, 0);
        }
        break;
    }

    func_01A8E0();
    if (D_001E6814 != 0 &&
        (D_003101B0.mode == 0 || D_003101B0.mode == D_001E6818)) {
        --D_001E6814;
    }

    if (D_001E6814 == 0) {
        func_0A32B0(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0B97E0();
    func_028FC0();
    D_001E6810 = func_0013D8();
}
