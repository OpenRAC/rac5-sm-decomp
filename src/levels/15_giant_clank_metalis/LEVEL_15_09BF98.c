/* RAC5 role
 * Symbol: func_09BF98
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_00151685
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_000F30. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_00240270 holds the screen number that selects one of the
 *   screen functions, and func_016A10 is called with mode 4 when the button
 *   bit 8 of func_06C668 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09BF98, LEVEL_21.REL + 0x09BF98; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09BF98 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_00240270;
extern unsigned char D_00151685;
extern Obj D_001516B0, D_001516D8;
extern int D_00151694, D_00151698;
extern float D_00151690;

extern void func_06BD98(void);
extern void func_0807D0(void);
extern unsigned int func_06C700(int);
extern void func_0B6D78(unsigned int);
extern void func_0B6D50(void);
extern void func_0932E8(Obj *);
extern void func_0B7D10(unsigned int);
extern void func_0BB590(void);
extern void func_0DE828(void);
extern void func_0F3BB8(void);
extern void func_0F32A0(void);
extern void func_089568(unsigned int);
extern void func_089558(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_06C558(int);
extern int func_06C668(int);
extern void func_0AADD8(int, int);
extern void func_0A4F90(void);
extern void func_0A5D38(void);
extern void func_0B38A0(void);
extern void func_0A1E28(void);
extern void func_0A9CC8(void);
extern void func_09FD50(void);
extern void func_0A08D0(void);
extern void func_0B02F8(void);
extern void func_0AB998(void);
extern void func_0B4B90(void);
extern void func_0B60E8(void);
extern void func_0B6380(void);
extern void func_0B66F8(void);
extern void func_09DCA8(void);
extern void func_09EF10(void);
extern void func_0A3D30(void);
extern void func_0A3F70(void);
extern void func_0A4640(void);
extern void func_0A67C0(void);
extern void func_0AA280(void);
extern void func_0A4BC8(void);
extern void func_0A9988(void);
extern void func_0AA408(void);
extern void func_0A40F0(void);
extern void func_0AC678(void);
extern void func_0AC7F8(void);
extern void func_0AD018(void);
extern void func_0AE8A8(void);
extern void func_0AF0B0(void);
extern void func_0B22A0(void);
extern void func_0A50F0(void);
extern void func_0B68F0(void);
extern void func_0A32C0(void);
extern void func_0A1270(void);
extern void func_016A10(int, int);
extern void func_0176D8(void);
extern void func_0868C8(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_09CB78(void);
extern void func_023930(void);
extern float func_000F30(void);

void func_09BF98(void)
{
    unsigned int input;

    if (!D_00151685) {
        return;
    }

    func_06BD98();
    func_0807D0();
    input = func_06C700(0x6B10);
    func_0B6D78(input);
    func_0B6D50();
    func_0932E8(&D_001516B0);
    func_0932E8(&D_001516D8);
    func_0B7D10(input);
    func_0BB590();
    func_0DE828();
    func_0F3BB8();
    func_0F32A0();
    func_089568(0xFFFFFFFF);
    func_089558(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_00240270.mode) {
    case 1: {
        char *slot = func_06C558(0xB82);
        int mask = func_06C668(0x82);

        func_0AADD8((int)slot, mask);
        break;
    }
    case 3:
        func_0A4F90();
        break;
    case 2:
        func_0A5D38();
        break;
    case 4:
        func_0B38A0();
        break;
    case 5:
        func_0A1E28();
        break;
    case 6:
        func_0A9CC8();
        break;
    case 7:
        func_09FD50();
        break;
    case 8:
        func_0A08D0();
        break;
    case 9:
    case 18:
        func_0B02F8();
        break;
    case 10:
        func_0AB998();
        break;
    case 11:
        func_0B4B90();
        break;
    case 21:
        func_0B60E8();
        break;
    case 22:
        func_0B6380();
        break;
    case 24:
        func_0B66F8();
        break;
    case 12:
        func_09DCA8();
        break;
    case 20:
        func_09EF10();
        break;
    case 13:
        func_0A3D30();
        break;
    case 26:
        func_0A3F70();
        break;
    case 27:
        func_0A4640();
        break;
    case 56:
        func_0A67C0();
        break;
    case 34:
        func_0AA280();
        break;
    case 35:
        func_0A4BC8();
        break;
    case 38:
        func_0A9988();
        break;
    case 37:
        func_0AA408();
        break;
    case 28:
        func_0A40F0();
        break;
    case 29:
        func_0AC678();
        break;
    case 30:
        func_0AC7F8();
        break;
    case 31:
        func_0AD018();
        break;
    case 32:
        func_0AE8A8();
        break;
    case 33:
        func_0AF0B0();
        break;
    case 14:
        func_0B22A0();
        break;
    case 15:
        func_0A50F0();
        break;
    case 19:
        func_0B68F0();
        break;
    case 16:
        func_0A32C0();
        break;
    case 17:
        func_0A1270();
        break;
    default:
        if (func_06C668(0x6B10) & 8) {
            func_016A10(4, 0);
        }
        break;
    }

    func_0176D8();
    if (D_00151694 != 0 &&
        (D_00240270.mode == 0 || D_00240270.mode == D_00151698)) {
        --D_00151694;
    }

    if (D_00151694 == 0) {
        func_0868C8(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_09CB78();
    func_023930();
    D_00151690 = func_000F30();
}
