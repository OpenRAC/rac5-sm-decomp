/* RAC5 role
 * Symbol: func_0B9EF8
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001EBD85
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_003148F0 holds the screen number that selects one of the
 *   screen functions, and func_019DC0 is called with mode 4 when the button
 *   bit 8 of func_0858E0 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B9EF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B9EF8 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_003148F0;
extern unsigned char D_001EBD85;
extern Obj D_001EBDB0, D_001EBDD8;
extern int D_001EBD94, D_001EBD98;
extern float D_001EBD90;

extern void func_085010(void);
extern void func_09E448(void);
extern unsigned int func_085978(int);
extern void func_0D4CE0(unsigned int);
extern void func_0D4CB8(void);
extern void func_0B0FE0(Obj *);
extern void func_0D5C78(unsigned int);
extern void func_0D94F8(void);
extern void func_1164E8(void);
extern void func_130668(void);
extern void func_12FD50(void);
extern void func_0A7260(unsigned int);
extern void func_0A7250(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_0857D0(int);
extern int func_0858E0(int);
extern void func_0C8D38(int, int);
extern void func_0C2EF0(void);
extern void func_0C3C98(void);
extern void func_0D1808(void);
extern void func_0BFD88(void);
extern void func_0C7C28(void);
extern void func_0BDCB0(void);
extern void func_0BE830(void);
extern void func_0CE260(void);
extern void func_0C98F8(void);
extern void func_0D2AF8(void);
extern void func_0D4050(void);
extern void func_0D42E8(void);
extern void func_0D4660(void);
extern void func_0BBC08(void);
extern void func_0BCE70(void);
extern void func_0C1C90(void);
extern void func_0C1ED0(void);
extern void func_0C25A0(void);
extern void func_0C4720(void);
extern void func_0C81E0(void);
extern void func_0C2B28(void);
extern void func_0C78E8(void);
extern void func_0C8368(void);
extern void func_0C2050(void);
extern void func_0CA5D8(void);
extern void func_0CA758(void);
extern void func_0CAF78(void);
extern void func_0CC808(void);
extern void func_0CD010(void);
extern void func_0D0208(void);
extern void func_0C3050(void);
extern void func_0D4858(void);
extern void func_0C1220(void);
extern void func_0BF1D0(void);
extern void func_019DC0(int, int);
extern void func_01AA88(void);
extern void func_0A45C0(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0BAAD8(void);
extern void func_028DD0(void);
extern float func_0013D8(void);

void func_0B9EF8(void)
{
    unsigned int input;

    if (!D_001EBD85) {
        return;
    }

    func_085010();
    func_09E448();
    input = func_085978(0x6B10);
    func_0D4CE0(input);
    func_0D4CB8();
    func_0B0FE0(&D_001EBDB0);
    func_0B0FE0(&D_001EBDD8);
    func_0D5C78(input);
    func_0D94F8();
    func_1164E8();
    func_130668();
    func_12FD50();
    func_0A7260(0xFFFFFFFF);
    func_0A7250(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_003148F0.mode) {
    case 1: {
        char *slot = func_0857D0(0xB82);
        int mask = func_0858E0(0x82);

        func_0C8D38((int)slot, mask);
        break;
    }
    case 3:
        func_0C2EF0();
        break;
    case 2:
        func_0C3C98();
        break;
    case 4:
        func_0D1808();
        break;
    case 5:
        func_0BFD88();
        break;
    case 6:
        func_0C7C28();
        break;
    case 7:
        func_0BDCB0();
        break;
    case 8:
        func_0BE830();
        break;
    case 9:
    case 18:
        func_0CE260();
        break;
    case 10:
        func_0C98F8();
        break;
    case 11:
        func_0D2AF8();
        break;
    case 21:
        func_0D4050();
        break;
    case 22:
        func_0D42E8();
        break;
    case 24:
        func_0D4660();
        break;
    case 12:
        func_0BBC08();
        break;
    case 20:
        func_0BCE70();
        break;
    case 13:
        func_0C1C90();
        break;
    case 26:
        func_0C1ED0();
        break;
    case 27:
        func_0C25A0();
        break;
    case 56:
        func_0C4720();
        break;
    case 34:
        func_0C81E0();
        break;
    case 35:
        func_0C2B28();
        break;
    case 38:
        func_0C78E8();
        break;
    case 37:
        func_0C8368();
        break;
    case 28:
        func_0C2050();
        break;
    case 29:
        func_0CA5D8();
        break;
    case 30:
        func_0CA758();
        break;
    case 31:
        func_0CAF78();
        break;
    case 32:
        func_0CC808();
        break;
    case 33:
        func_0CD010();
        break;
    case 14:
        func_0D0208();
        break;
    case 15:
        func_0C3050();
        break;
    case 19:
        func_0D4858();
        break;
    case 16:
        func_0C1220();
        break;
    case 17:
        func_0BF1D0();
        break;
    default:
        if (func_0858E0(0x6B10) & 8) {
            func_019DC0(4, 0);
        }
        break;
    }

    func_01AA88();
    if (D_001EBD94 != 0 &&
        (D_003148F0.mode == 0 || D_003148F0.mode == D_001EBD98)) {
        --D_001EBD94;
    }

    if (D_001EBD94 == 0) {
        func_0A45C0(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0BAAD8();
    func_028DD0();
    D_001EBD90 = func_0013D8();
}
