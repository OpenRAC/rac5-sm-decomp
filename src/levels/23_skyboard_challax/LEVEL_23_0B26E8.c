/* RAC5 role
 * Symbol: func_0B26E8
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001CFE05
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_002F9E70 holds the screen number that selects one of the
 *   screen functions, and func_019338 is called with mode 4 when the button
 *   bit 8 of func_07DE48 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B26E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B26E8 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_002F9E70;
extern unsigned char D_001CFE05;
extern Obj D_001CFE30, D_001CFE58;
extern int D_001CFE14, D_001CFE18;
extern float D_001CFE10;

extern void func_07D578(void);
extern void func_096BD8(void);
extern unsigned int func_07DEE0(int);
extern void func_0CD568(unsigned int);
extern void func_0CD540(void);
extern void func_0A9800(Obj *);
extern void func_0CE500(unsigned int);
extern void func_0D1D80(void);
extern void func_10BA30(void);
extern void func_126468(void);
extern void func_125B50(void);
extern void func_09FA10(unsigned int);
extern void func_09FA00(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_07DD38(int);
extern int func_07DE48(int);
extern void func_0C15C8(int, int);
extern void func_0BB6E8(void);
extern void func_0BC490(void);
extern void func_0CA090(void);
extern void func_0B8580(void);
extern void func_0C0420(void);
extern void func_0B64A8(void);
extern void func_0B7028(void);
extern void func_0C6AE8(void);
extern void func_0C2188(void);
extern void func_0CB380(void);
extern void func_0CC8D8(void);
extern void func_0CCB70(void);
extern void func_0CCEE8(void);
extern void func_0B4400(void);
extern void func_0B5668(void);
extern void func_0BA488(void);
extern void func_0BA6C8(void);
extern void func_0BAD98(void);
extern void func_0BCF18(void);
extern void func_0C09D8(void);
extern void func_0BB320(void);
extern void func_0C00E0(void);
extern void func_0C0BE8(void);
extern void func_0BA848(void);
extern void func_0C2E68(void);
extern void func_0C2FE8(void);
extern void func_0C3808(void);
extern void func_0C5098(void);
extern void func_0C58A0(void);
extern void func_0C8A90(void);
extern void func_0BB848(void);
extern void func_0CD0E0(void);
extern void func_0B9A18(void);
extern void func_0B79C8(void);
extern void func_019338(int, int);
extern void func_01A000(void);
extern void func_09CD40(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0B32D0(void);
extern void func_027CC8(void);
extern float func_0013D8(void);

void func_0B26E8(void)
{
    unsigned int input;

    if (!D_001CFE05) {
        return;
    }

    func_07D578();
    func_096BD8();
    input = func_07DEE0(0x6B10);
    func_0CD568(input);
    func_0CD540();
    func_0A9800(&D_001CFE30);
    func_0A9800(&D_001CFE58);
    func_0CE500(input);
    func_0D1D80();
    func_10BA30();
    func_126468();
    func_125B50();
    func_09FA10(0xFFFFFFFF);
    func_09FA00(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_002F9E70.mode) {
    case 1: {
        char *slot = func_07DD38(0xB82);
        int mask = func_07DE48(0x82);

        func_0C15C8((int)slot, mask);
        break;
    }
    case 3:
        func_0BB6E8();
        break;
    case 2:
        func_0BC490();
        break;
    case 4:
        func_0CA090();
        break;
    case 5:
        func_0B8580();
        break;
    case 6:
        func_0C0420();
        break;
    case 7:
        func_0B64A8();
        break;
    case 8:
        func_0B7028();
        break;
    case 9:
    case 18:
        func_0C6AE8();
        break;
    case 10:
        func_0C2188();
        break;
    case 11:
        func_0CB380();
        break;
    case 21:
        func_0CC8D8();
        break;
    case 22:
        func_0CCB70();
        break;
    case 24:
        func_0CCEE8();
        break;
    case 12:
        func_0B4400();
        break;
    case 20:
        func_0B5668();
        break;
    case 13:
        func_0BA488();
        break;
    case 26:
        func_0BA6C8();
        break;
    case 27:
        func_0BAD98();
        break;
    case 56:
        func_0BCF18();
        break;
    case 34:
        func_0C09D8();
        break;
    case 35:
        func_0BB320();
        break;
    case 38:
        func_0C00E0();
        break;
    case 37:
        func_0C0BE8();
        break;
    case 28:
        func_0BA848();
        break;
    case 29:
        func_0C2E68();
        break;
    case 30:
        func_0C2FE8();
        break;
    case 31:
        func_0C3808();
        break;
    case 32:
        func_0C5098();
        break;
    case 33:
        func_0C58A0();
        break;
    case 14:
        func_0C8A90();
        break;
    case 15:
        func_0BB848();
        break;
    case 19:
        func_0CD0E0();
        break;
    case 16:
        func_0B9A18();
        break;
    case 17:
        func_0B79C8();
        break;
    default:
        if (func_07DE48(0x6B10) & 8) {
            func_019338(4, 0);
        }
        break;
    }

    func_01A000();
    if (D_001CFE14 != 0 &&
        (D_002F9E70.mode == 0 || D_002F9E70.mode == D_001CFE18)) {
        --D_001CFE14;
    }

    if (D_001CFE14 == 0) {
        func_09CD40(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0B32D0();
    func_027CC8();
    D_001CFE10 = func_0013D8();
}
