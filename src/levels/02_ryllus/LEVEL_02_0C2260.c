/* RAC5 role
 * Symbol: func_0C2260
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_002119C5
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_0033FF30 holds the screen number that selects one of the
 *   screen functions, and func_01B188 is called with mode 4 when the button
 *   bit 8 of func_08E8B8 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C2260; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C2260 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_0033FF30;
extern unsigned char D_002119C5;
extern Obj D_002119F0, D_00211A18;
extern int D_002119D4, D_002119D8;
extern float D_002119D0;

extern void func_08DFE8(void);
extern void func_0A6780(void);
extern unsigned int func_08E950(int);
extern void func_0DD0C8(unsigned int);
extern void func_0DD0A0(void);
extern void func_0B9330(Obj *);
extern void func_0DE060(unsigned int);
extern void func_0E18E0(void);
extern void func_120810(void);
extern void func_13B0A0(void);
extern void func_13A788(void);
extern void func_0AF5B0(unsigned int);
extern void func_0AF5A0(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_08E7A8(int);
extern int func_08E8B8(int);
extern void func_0D10A0(int, int);
extern void func_0CB258(void);
extern void func_0CC000(void);
extern void func_0D9BF0(void);
extern void func_0C80F0(void);
extern void func_0CFF90(void);
extern void func_0C6018(void);
extern void func_0C6B98(void);
extern void func_0D6648(void);
extern void func_0D1CE0(void);
extern void func_0DAEE0(void);
extern void func_0DC438(void);
extern void func_0DC6D0(void);
extern void func_0DCA48(void);
extern void func_0C3F70(void);
extern void func_0C51D8(void);
extern void func_0C9FF8(void);
extern void func_0CA238(void);
extern void func_0CA908(void);
extern void func_0CCA88(void);
extern void func_0D0548(void);
extern void func_0CAE90(void);
extern void func_0CFC50(void);
extern void func_0D06D0(void);
extern void func_0CA3B8(void);
extern void func_0D29C0(void);
extern void func_0D2B40(void);
extern void func_0D3360(void);
extern void func_0D4BF0(void);
extern void func_0D53F8(void);
extern void func_0D85F0(void);
extern void func_0CB3B8(void);
extern void func_0DCC40(void);
extern void func_0C9588(void);
extern void func_0C7538(void);
extern void func_01B188(int, int);
extern void func_01BE50(void);
extern void func_0AC910(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0C2E40(void);
extern void func_02A920(void);
extern float func_0013D8(void);

void func_0C2260(void)
{
    unsigned int input;

    if (!D_002119C5) {
        return;
    }

    func_08DFE8();
    func_0A6780();
    input = func_08E950(0x6B10);
    func_0DD0C8(input);
    func_0DD0A0();
    func_0B9330(&D_002119F0);
    func_0B9330(&D_00211A18);
    func_0DE060(input);
    func_0E18E0();
    func_120810();
    func_13B0A0();
    func_13A788();
    func_0AF5B0(0xFFFFFFFF);
    func_0AF5A0(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_0033FF30.mode) {
    case 1: {
        char *slot = func_08E7A8(0xB82);
        int mask = func_08E8B8(0x82);

        func_0D10A0((int)slot, mask);
        break;
    }
    case 3:
        func_0CB258();
        break;
    case 2:
        func_0CC000();
        break;
    case 4:
        func_0D9BF0();
        break;
    case 5:
        func_0C80F0();
        break;
    case 6:
        func_0CFF90();
        break;
    case 7:
        func_0C6018();
        break;
    case 8:
        func_0C6B98();
        break;
    case 9:
    case 18:
        func_0D6648();
        break;
    case 10:
        func_0D1CE0();
        break;
    case 11:
        func_0DAEE0();
        break;
    case 21:
        func_0DC438();
        break;
    case 22:
        func_0DC6D0();
        break;
    case 24:
        func_0DCA48();
        break;
    case 12:
        func_0C3F70();
        break;
    case 20:
        func_0C51D8();
        break;
    case 13:
        func_0C9FF8();
        break;
    case 26:
        func_0CA238();
        break;
    case 27:
        func_0CA908();
        break;
    case 56:
        func_0CCA88();
        break;
    case 34:
        func_0D0548();
        break;
    case 35:
        func_0CAE90();
        break;
    case 38:
        func_0CFC50();
        break;
    case 37:
        func_0D06D0();
        break;
    case 28:
        func_0CA3B8();
        break;
    case 29:
        func_0D29C0();
        break;
    case 30:
        func_0D2B40();
        break;
    case 31:
        func_0D3360();
        break;
    case 32:
        func_0D4BF0();
        break;
    case 33:
        func_0D53F8();
        break;
    case 14:
        func_0D85F0();
        break;
    case 15:
        func_0CB3B8();
        break;
    case 19:
        func_0DCC40();
        break;
    case 16:
        func_0C9588();
        break;
    case 17:
        func_0C7538();
        break;
    default:
        if (func_08E8B8(0x6B10) & 8) {
            func_01B188(4, 0);
        }
        break;
    }

    func_01BE50();
    if (D_002119D4 != 0 &&
        (D_0033FF30.mode == 0 || D_0033FF30.mode == D_002119D8)) {
        --D_002119D4;
    }

    if (D_002119D4 == 0) {
        func_0AC910(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0C2E40();
    func_02A920();
    D_002119D0 = func_0013D8();
}
