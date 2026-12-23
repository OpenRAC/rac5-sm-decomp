/* RAC5 role
 * Symbol: func_0BD9B0
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_00210D05
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_0033E330 holds the screen number that selects one of the
 *   screen functions, and func_01AEE8 is called with mode 4 when the button
 *   bit 8 of func_08A058 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0BD9B0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0BD9B0 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_0033E330;
extern unsigned char D_00210D05;
extern Obj D_00210D30, D_00210D58;
extern int D_00210D14, D_00210D18;
extern float D_00210D10;

extern void func_089788(void);
extern void func_0A1E70(void);
extern unsigned int func_08A0F0(int);
extern void func_0D8798(unsigned int);
extern void func_0D8770(void);
extern void func_0B4A80(Obj *);
extern void func_0D9730(unsigned int);
extern void func_0DCFB0(void);
extern void func_11D518(void);
extern void func_137CF0(void);
extern void func_1373D8(void);
extern void func_0AACA0(unsigned int);
extern void func_0AAC90(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_089F48(int);
extern int func_08A058(int);
extern void func_0CC7F0(int, int);
extern void func_0C69A8(void);
extern void func_0C7750(void);
extern void func_0D52C0(void);
extern void func_0C3840(void);
extern void func_0CB6E0(void);
extern void func_0C1768(void);
extern void func_0C22E8(void);
extern void func_0D1D18(void);
extern void func_0CD3B0(void);
extern void func_0D65B0(void);
extern void func_0D7B08(void);
extern void func_0D7DA0(void);
extern void func_0D8118(void);
extern void func_0BF6C0(void);
extern void func_0C0928(void);
extern void func_0C5748(void);
extern void func_0C5988(void);
extern void func_0C6058(void);
extern void func_0C81D8(void);
extern void func_0CBC98(void);
extern void func_0C65E0(void);
extern void func_0CB3A0(void);
extern void func_0CBE20(void);
extern void func_0C5B08(void);
extern void func_0CE090(void);
extern void func_0CE210(void);
extern void func_0CEA30(void);
extern void func_0D02C0(void);
extern void func_0D0AC8(void);
extern void func_0D3CC0(void);
extern void func_0C6B08(void);
extern void func_0D8310(void);
extern void func_0C4CD8(void);
extern void func_0C2C88(void);
extern void func_01AEE8(int, int);
extern void func_01BBB0(void);
extern void func_0A8000(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0BE590(void);
extern void func_02A498(void);
extern float func_0013D8(void);

void func_0BD9B0(void)
{
    unsigned int input;

    if (!D_00210D05) {
        return;
    }

    func_089788();
    func_0A1E70();
    input = func_08A0F0(0x6B10);
    func_0D8798(input);
    func_0D8770();
    func_0B4A80(&D_00210D30);
    func_0B4A80(&D_00210D58);
    func_0D9730(input);
    func_0DCFB0();
    func_11D518();
    func_137CF0();
    func_1373D8();
    func_0AACA0(0xFFFFFFFF);
    func_0AAC90(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_0033E330.mode) {
    case 1: {
        char *slot = func_089F48(0xB82);
        int mask = func_08A058(0x82);

        func_0CC7F0((int)slot, mask);
        break;
    }
    case 3:
        func_0C69A8();
        break;
    case 2:
        func_0C7750();
        break;
    case 4:
        func_0D52C0();
        break;
    case 5:
        func_0C3840();
        break;
    case 6:
        func_0CB6E0();
        break;
    case 7:
        func_0C1768();
        break;
    case 8:
        func_0C22E8();
        break;
    case 9:
    case 18:
        func_0D1D18();
        break;
    case 10:
        func_0CD3B0();
        break;
    case 11:
        func_0D65B0();
        break;
    case 21:
        func_0D7B08();
        break;
    case 22:
        func_0D7DA0();
        break;
    case 24:
        func_0D8118();
        break;
    case 12:
        func_0BF6C0();
        break;
    case 20:
        func_0C0928();
        break;
    case 13:
        func_0C5748();
        break;
    case 26:
        func_0C5988();
        break;
    case 27:
        func_0C6058();
        break;
    case 56:
        func_0C81D8();
        break;
    case 34:
        func_0CBC98();
        break;
    case 35:
        func_0C65E0();
        break;
    case 38:
        func_0CB3A0();
        break;
    case 37:
        func_0CBE20();
        break;
    case 28:
        func_0C5B08();
        break;
    case 29:
        func_0CE090();
        break;
    case 30:
        func_0CE210();
        break;
    case 31:
        func_0CEA30();
        break;
    case 32:
        func_0D02C0();
        break;
    case 33:
        func_0D0AC8();
        break;
    case 14:
        func_0D3CC0();
        break;
    case 15:
        func_0C6B08();
        break;
    case 19:
        func_0D8310();
        break;
    case 16:
        func_0C4CD8();
        break;
    case 17:
        func_0C2C88();
        break;
    default:
        if (func_08A058(0x6B10) & 8) {
            func_01AEE8(4, 0);
        }
        break;
    }

    func_01BBB0();
    if (D_00210D14 != 0 &&
        (D_0033E330.mode == 0 || D_0033E330.mode == D_00210D18)) {
        --D_00210D14;
    }

    if (D_00210D14 == 0) {
        func_0A8000(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0BE590();
    func_02A498();
    D_00210D10 = func_0013D8();
}
