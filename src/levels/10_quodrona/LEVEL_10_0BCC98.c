/* RAC5 role
 * Symbol: func_0BCC98
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_00205A05
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_001168. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_00331E30 holds the screen number that selects one of the
 *   screen functions, and func_019EA8 is called with mode 4 when the button
 *   bit 8 of func_0882F0 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BCC98; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BCC98 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_00331E30;
extern unsigned char D_00205A05;
extern Obj D_00205A30, D_00205A58;
extern int D_00205A14, D_00205A18;
extern float D_00205A10;

extern void func_087A20(void);
extern void func_0A0F70(void);
extern unsigned int func_088388(int);
extern void func_0D7B78(unsigned int);
extern void func_0D7B50(void);
extern void func_0B3BF8(Obj *);
extern void func_0D8B10(unsigned int);
extern void func_0DC390(void);
extern void func_1186E0(void);
extern void func_132B70(void);
extern void func_132258(void);
extern void func_0A9DB8(unsigned int);
extern void func_0A9DA8(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_0881E0(int);
extern int func_0882F0(int);
extern void func_0CBBD0(int, int);
extern void func_0C5C98(void);
extern void func_0C6A68(void);
extern void func_0D46A0(void);
extern void func_0C2B30(void);
extern void func_0CAAC0(void);
extern void func_0C0A58(void);
extern void func_0C15D8(void);
extern void func_0D10F8(void);
extern void func_0CC790(void);
extern void func_0D5990(void);
extern void func_0D6EE8(void);
extern void func_0D7180(void);
extern void func_0D74F8(void);
extern void func_0BE9B0(void);
extern void func_0BFC18(void);
extern void func_0C4A38(void);
extern void func_0C4C78(void);
extern void func_0C5348(void);
extern void func_0C74F0(void);
extern void func_0CB078(void);
extern void func_0C58D0(void);
extern void func_0CA780(void);
extern void func_0CB200(void);
extern void func_0C4DF8(void);
extern void func_0CD470(void);
extern void func_0CD5F0(void);
extern void func_0CDE10(void);
extern void func_0CF6A0(void);
extern void func_0CFEA8(void);
extern void func_0D30A0(void);
extern void func_0C5E20(void);
extern void func_0D76F0(void);
extern void func_0C3FC8(void);
extern void func_0C1F78(void);
extern void func_019EA8(int, int);
extern void func_01AB70(void);
extern void func_0A7118(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0BD880(void);
extern void func_029F30(void);
extern float func_001168(void);

void func_0BCC98(void)
{
    unsigned int input;

    if (!D_00205A05) {
        return;
    }

    func_087A20();
    func_0A0F70();
    input = func_088388(0x6B10);
    func_0D7B78(input);
    func_0D7B50();
    func_0B3BF8(&D_00205A30);
    func_0B3BF8(&D_00205A58);
    func_0D8B10(input);
    func_0DC390();
    func_1186E0();
    func_132B70();
    func_132258();
    func_0A9DB8(0xFFFFFFFF);
    func_0A9DA8(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_00331E30.mode) {
    case 1: {
        char *slot = func_0881E0(0xB82);
        int mask = func_0882F0(0x82);

        func_0CBBD0((int)slot, mask);
        break;
    }
    case 3:
        func_0C5C98();
        break;
    case 2:
        func_0C6A68();
        break;
    case 4:
        func_0D46A0();
        break;
    case 5:
        func_0C2B30();
        break;
    case 6:
        func_0CAAC0();
        break;
    case 7:
        func_0C0A58();
        break;
    case 8:
        func_0C15D8();
        break;
    case 9:
    case 18:
        func_0D10F8();
        break;
    case 10:
        func_0CC790();
        break;
    case 11:
        func_0D5990();
        break;
    case 21:
        func_0D6EE8();
        break;
    case 22:
        func_0D7180();
        break;
    case 24:
        func_0D74F8();
        break;
    case 12:
        func_0BE9B0();
        break;
    case 20:
        func_0BFC18();
        break;
    case 13:
        func_0C4A38();
        break;
    case 26:
        func_0C4C78();
        break;
    case 27:
        func_0C5348();
        break;
    case 56:
        func_0C74F0();
        break;
    case 34:
        func_0CB078();
        break;
    case 35:
        func_0C58D0();
        break;
    case 38:
        func_0CA780();
        break;
    case 37:
        func_0CB200();
        break;
    case 28:
        func_0C4DF8();
        break;
    case 29:
        func_0CD470();
        break;
    case 30:
        func_0CD5F0();
        break;
    case 31:
        func_0CDE10();
        break;
    case 32:
        func_0CF6A0();
        break;
    case 33:
        func_0CFEA8();
        break;
    case 14:
        func_0D30A0();
        break;
    case 15:
        func_0C5E20();
        break;
    case 19:
        func_0D76F0();
        break;
    case 16:
        func_0C3FC8();
        break;
    case 17:
        func_0C1F78();
        break;
    default:
        if (func_0882F0(0x6B10) & 8) {
            func_019EA8(4, 0);
        }
        break;
    }

    func_01AB70();
    if (D_00205A14 != 0 &&
        (D_00331E30.mode == 0 || D_00331E30.mode == D_00205A18)) {
        --D_00205A14;
    }

    if (D_00205A14 == 0) {
        func_0A7118(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0BD880();
    func_029F30();
    D_00205A10 = func_001168();
}
