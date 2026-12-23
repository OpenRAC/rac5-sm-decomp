/* RAC5 role
 * Symbol: func_0BB738
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_00215085
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_001400. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_003438B0 holds the screen number that selects one of the
 *   screen functions, and func_01A590 is called with mode 4 when the button
 *   bit 8 of func_087DE0 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BB738; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BB738 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_003438B0;
extern unsigned char D_00215085;
extern Obj D_002150B0, D_002150D8;
extern int D_00215094, D_00215098;
extern float D_00215090;

extern void func_087510(void);
extern void func_09FC18(void);
extern unsigned int func_087E78(int);
extern void func_0D6520(unsigned int);
extern void func_0D64F8(void);
extern void func_0B2808(Obj *);
extern void func_0D74B8(unsigned int);
extern void func_0DAD38(void);
extern void func_118638(void);
extern void func_1330B8(void);
extern void func_1327A0(void);
extern void func_0A8A20(unsigned int);
extern void func_0A8A10(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_087CD0(int);
extern int func_087DE0(int);
extern void func_0CA578(int, int);
extern void func_0C4730(void);
extern void func_0C54D8(void);
extern void func_0D3048(void);
extern void func_0C15C8(void);
extern void func_0C9468(void);
extern void func_0BF4F0(void);
extern void func_0C0070(void);
extern void func_0CFAA0(void);
extern void func_0CB138(void);
extern void func_0D4338(void);
extern void func_0D5890(void);
extern void func_0D5B28(void);
extern void func_0D5EA0(void);
extern void func_0BD448(void);
extern void func_0BE6B0(void);
extern void func_0C34D0(void);
extern void func_0C3710(void);
extern void func_0C3DE0(void);
extern void func_0C5F60(void);
extern void func_0C9A20(void);
extern void func_0C4368(void);
extern void func_0C9128(void);
extern void func_0C9BA8(void);
extern void func_0C3890(void);
extern void func_0CBE18(void);
extern void func_0CBF98(void);
extern void func_0CC7B8(void);
extern void func_0CE048(void);
extern void func_0CE850(void);
extern void func_0D1A48(void);
extern void func_0C4890(void);
extern void func_0D6098(void);
extern void func_0C2A60(void);
extern void func_0C0A10(void);
extern void func_01A590(int, int);
extern void func_01B258(void);
extern void func_0A5D80(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0BC318(void);
extern void func_029F50(void);
extern float func_001400(void);

void func_0BB738(void)
{
    unsigned int input;

    if (!D_00215085) {
        return;
    }

    func_087510();
    func_09FC18();
    input = func_087E78(0x6B10);
    func_0D6520(input);
    func_0D64F8();
    func_0B2808(&D_002150B0);
    func_0B2808(&D_002150D8);
    func_0D74B8(input);
    func_0DAD38();
    func_118638();
    func_1330B8();
    func_1327A0();
    func_0A8A20(0xFFFFFFFF);
    func_0A8A10(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_003438B0.mode) {
    case 1: {
        char *slot = func_087CD0(0xB82);
        int mask = func_087DE0(0x82);

        func_0CA578((int)slot, mask);
        break;
    }
    case 3:
        func_0C4730();
        break;
    case 2:
        func_0C54D8();
        break;
    case 4:
        func_0D3048();
        break;
    case 5:
        func_0C15C8();
        break;
    case 6:
        func_0C9468();
        break;
    case 7:
        func_0BF4F0();
        break;
    case 8:
        func_0C0070();
        break;
    case 9:
    case 18:
        func_0CFAA0();
        break;
    case 10:
        func_0CB138();
        break;
    case 11:
        func_0D4338();
        break;
    case 21:
        func_0D5890();
        break;
    case 22:
        func_0D5B28();
        break;
    case 24:
        func_0D5EA0();
        break;
    case 12:
        func_0BD448();
        break;
    case 20:
        func_0BE6B0();
        break;
    case 13:
        func_0C34D0();
        break;
    case 26:
        func_0C3710();
        break;
    case 27:
        func_0C3DE0();
        break;
    case 56:
        func_0C5F60();
        break;
    case 34:
        func_0C9A20();
        break;
    case 35:
        func_0C4368();
        break;
    case 38:
        func_0C9128();
        break;
    case 37:
        func_0C9BA8();
        break;
    case 28:
        func_0C3890();
        break;
    case 29:
        func_0CBE18();
        break;
    case 30:
        func_0CBF98();
        break;
    case 31:
        func_0CC7B8();
        break;
    case 32:
        func_0CE048();
        break;
    case 33:
        func_0CE850();
        break;
    case 14:
        func_0D1A48();
        break;
    case 15:
        func_0C4890();
        break;
    case 19:
        func_0D6098();
        break;
    case 16:
        func_0C2A60();
        break;
    case 17:
        func_0C0A10();
        break;
    default:
        if (func_087DE0(0x6B10) & 8) {
            func_01A590(4, 0);
        }
        break;
    }

    func_01B258();
    if (D_00215094 != 0 &&
        (D_003438B0.mode == 0 || D_003438B0.mode == D_00215098)) {
        --D_00215094;
    }

    if (D_00215094 == 0) {
        func_0A5D80(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0BC318();
    func_029F50();
    D_00215090 = func_001400();
}
