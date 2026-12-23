/* RAC5 role
 * Symbol: func_0A9DF8
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_0015BD85
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_001148. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_0027E5F0 holds the screen number that selects one of the
 *   screen functions, and func_016E40 is called with mode 4 when the button
 *   bit 8 of func_0793A0 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A9DF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A9DF8 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_0027E5F0;
extern unsigned char D_0015BD85;
extern Obj D_0015BDB0, D_0015BDD8;
extern int D_0015BD94, D_0015BD98;
extern float D_0015BD90;

extern void func_078AD0(void);
extern void func_08E510(void);
extern unsigned int func_079438(int);
extern void func_0C4C78(unsigned int);
extern void func_0C4C50(void);
extern void func_0A10A0(Obj *);
extern void func_0C5C10(unsigned int);
extern void func_0C9490(void);
extern void func_0F4988(void);
extern void func_10C1C0(void);
extern void func_10B8A8(void);
extern void func_0972B0(unsigned int);
extern void func_0972A0(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_079290(int);
extern int func_0793A0(int);
extern void func_0B8CD8(int, int);
extern void func_0B2DF8(void);
extern void func_0B3BA0(void);
extern void func_0C17A0(void);
extern void func_0AFC90(void);
extern void func_0B7B30(void);
extern void func_0ADBB8(void);
extern void func_0AE738(void);
extern void func_0BE1F8(void);
extern void func_0B9898(void);
extern void func_0C2A90(void);
extern void func_0C3FE8(void);
extern void func_0C4280(void);
extern void func_0C45F8(void);
extern void func_0ABB10(void);
extern void func_0ACD78(void);
extern void func_0B1B98(void);
extern void func_0B1DD8(void);
extern void func_0B24A8(void);
extern void func_0B4628(void);
extern void func_0B80E8(void);
extern void func_0B2A30(void);
extern void func_0B77F0(void);
extern void func_0B82F8(void);
extern void func_0B1F58(void);
extern void func_0BA578(void);
extern void func_0BA6F8(void);
extern void func_0BAF18(void);
extern void func_0BC7A8(void);
extern void func_0BCFB0(void);
extern void func_0C01A0(void);
extern void func_0B2F58(void);
extern void func_0C47F0(void);
extern void func_0B1128(void);
extern void func_0AF0D8(void);
extern void func_016E40(int, int);
extern void func_017B08(void);
extern void func_0945E0(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0AA9E0(void);
extern void func_0246F0(void);
extern float func_001148(void);

void func_0A9DF8(void)
{
    unsigned int input;

    if (!D_0015BD85) {
        return;
    }

    func_078AD0();
    func_08E510();
    input = func_079438(0x6B10);
    func_0C4C78(input);
    func_0C4C50();
    func_0A10A0(&D_0015BDB0);
    func_0A10A0(&D_0015BDD8);
    func_0C5C10(input);
    func_0C9490();
    func_0F4988();
    func_10C1C0();
    func_10B8A8();
    func_0972B0(0xFFFFFFFF);
    func_0972A0(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_0027E5F0.mode) {
    case 1: {
        char *slot = func_079290(0xB82);
        int mask = func_0793A0(0x82);

        func_0B8CD8((int)slot, mask);
        break;
    }
    case 3:
        func_0B2DF8();
        break;
    case 2:
        func_0B3BA0();
        break;
    case 4:
        func_0C17A0();
        break;
    case 5:
        func_0AFC90();
        break;
    case 6:
        func_0B7B30();
        break;
    case 7:
        func_0ADBB8();
        break;
    case 8:
        func_0AE738();
        break;
    case 9:
    case 18:
        func_0BE1F8();
        break;
    case 10:
        func_0B9898();
        break;
    case 11:
        func_0C2A90();
        break;
    case 21:
        func_0C3FE8();
        break;
    case 22:
        func_0C4280();
        break;
    case 24:
        func_0C45F8();
        break;
    case 12:
        func_0ABB10();
        break;
    case 20:
        func_0ACD78();
        break;
    case 13:
        func_0B1B98();
        break;
    case 26:
        func_0B1DD8();
        break;
    case 27:
        func_0B24A8();
        break;
    case 56:
        func_0B4628();
        break;
    case 34:
        func_0B80E8();
        break;
    case 35:
        func_0B2A30();
        break;
    case 38:
        func_0B77F0();
        break;
    case 37:
        func_0B82F8();
        break;
    case 28:
        func_0B1F58();
        break;
    case 29:
        func_0BA578();
        break;
    case 30:
        func_0BA6F8();
        break;
    case 31:
        func_0BAF18();
        break;
    case 32:
        func_0BC7A8();
        break;
    case 33:
        func_0BCFB0();
        break;
    case 14:
        func_0C01A0();
        break;
    case 15:
        func_0B2F58();
        break;
    case 19:
        func_0C47F0();
        break;
    case 16:
        func_0B1128();
        break;
    case 17:
        func_0AF0D8();
        break;
    default:
        if (func_0793A0(0x6B10) & 8) {
            func_016E40(4, 0);
        }
        break;
    }

    func_017B08();
    if (D_0015BD94 != 0 &&
        (D_0027E5F0.mode == 0 || D_0027E5F0.mode == D_0015BD98)) {
        --D_0015BD94;
    }

    if (D_0015BD94 == 0) {
        func_0945E0(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0AA9E0();
    func_0246F0();
    D_0015BD90 = func_001148();
}
