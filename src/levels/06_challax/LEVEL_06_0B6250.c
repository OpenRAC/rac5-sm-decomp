/* RAC5 role
 * Symbol: func_0B6250
 * Name: PAUSEMODE_Update
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Runs one frame of the pause mode when the byte flag D_001EB905
 *   is set. It updates the pads and the shared HUD helpers with the pressed
 *   buttons, resets the text colours, updates the sound, calls the update
 *   function of the current screen, counts down and refreshes the fade behind
 *   the menu, and stores a float returned by func_0013D8. When no screen
 *   matches, a button leaves the pause mode.
 * Evidence: D_003157B0 holds the screen number that selects one of the
 *   screen functions, and func_019028 is called with mode 4 when the button
 *   bit 8 of func_080E00 is set. The very similar function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_Update; there the last value is
 *   the field of view of the camera, which is not checked here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B6250; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B6250 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

extern Scene D_003157B0;
extern unsigned char D_001EB905;
extern Obj D_001EB930, D_001EB958;
extern int D_001EB914, D_001EB918;
extern float D_001EB910;

extern void func_080530(void);
extern void func_09A668(void);
extern unsigned int func_080E98(int);
extern void func_0D1038(unsigned int);
extern void func_0D1010(void);
extern void func_0AD260(Obj *);
extern void func_0D1FD0(unsigned int);
extern void func_0D5850(void);
extern void func_110A98(void);
extern void func_12B3C0(void);
extern void func_12AAA8(void);
extern void func_0A3470(unsigned int);
extern void func_0A3460(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern char * func_080CF0(int);
extern int func_080E00(int);
extern void func_0C5090(int, int);
extern void func_0BF248(void);
extern void func_0BFFF0(void);
extern void func_0CDB60(void);
extern void func_0BC0E0(void);
extern void func_0C3F80(void);
extern void func_0BA008(void);
extern void func_0BAB88(void);
extern void func_0CA5B8(void);
extern void func_0C5C50(void);
extern void func_0CEE50(void);
extern void func_0D03A8(void);
extern void func_0D0640(void);
extern void func_0D09B8(void);
extern void func_0B7F60(void);
extern void func_0B91C8(void);
extern void func_0BDFE8(void);
extern void func_0BE228(void);
extern void func_0BE8F8(void);
extern void func_0C0A78(void);
extern void func_0C4538(void);
extern void func_0BEE80(void);
extern void func_0C3C40(void);
extern void func_0C46C0(void);
extern void func_0BE3A8(void);
extern void func_0C6930(void);
extern void func_0C6AB0(void);
extern void func_0C72D0(void);
extern void func_0C8B60(void);
extern void func_0C9368(void);
extern void func_0CC560(void);
extern void func_0BF3A8(void);
extern void func_0D0BB0(void);
extern void func_0BD578(void);
extern void func_0BB528(void);
extern void func_019028(int, int);
extern void func_019CF0(void);
extern void func_0A07D0(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0B6E30(void);
extern void func_028540(void);
extern float func_0013D8(void);

void func_0B6250(void)
{
    unsigned int input;

    if (!D_001EB905) {
        return;
    }

    func_080530();
    func_09A668();
    input = func_080E98(0x6B10);
    func_0D1038(input);
    func_0D1010();
    func_0AD260(&D_001EB930);
    func_0AD260(&D_001EB958);
    func_0D1FD0(input);
    func_0D5850();
    func_110A98();
    func_12B3C0();
    func_12AAA8();
    func_0A3470(0xFFFFFFFF);
    func_0A3460(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    switch (D_003157B0.mode) {
    case 1: {
        char *slot = func_080CF0(0xB82);
        int mask = func_080E00(0x82);

        func_0C5090((int)slot, mask);
        break;
    }
    case 3:
        func_0BF248();
        break;
    case 2:
        func_0BFFF0();
        break;
    case 4:
        func_0CDB60();
        break;
    case 5:
        func_0BC0E0();
        break;
    case 6:
        func_0C3F80();
        break;
    case 7:
        func_0BA008();
        break;
    case 8:
        func_0BAB88();
        break;
    case 9:
    case 18:
        func_0CA5B8();
        break;
    case 10:
        func_0C5C50();
        break;
    case 11:
        func_0CEE50();
        break;
    case 21:
        func_0D03A8();
        break;
    case 22:
        func_0D0640();
        break;
    case 24:
        func_0D09B8();
        break;
    case 12:
        func_0B7F60();
        break;
    case 20:
        func_0B91C8();
        break;
    case 13:
        func_0BDFE8();
        break;
    case 26:
        func_0BE228();
        break;
    case 27:
        func_0BE8F8();
        break;
    case 56:
        func_0C0A78();
        break;
    case 34:
        func_0C4538();
        break;
    case 35:
        func_0BEE80();
        break;
    case 38:
        func_0C3C40();
        break;
    case 37:
        func_0C46C0();
        break;
    case 28:
        func_0BE3A8();
        break;
    case 29:
        func_0C6930();
        break;
    case 30:
        func_0C6AB0();
        break;
    case 31:
        func_0C72D0();
        break;
    case 32:
        func_0C8B60();
        break;
    case 33:
        func_0C9368();
        break;
    case 14:
        func_0CC560();
        break;
    case 15:
        func_0BF3A8();
        break;
    case 19:
        func_0D0BB0();
        break;
    case 16:
        func_0BD578();
        break;
    case 17:
        func_0BB528();
        break;
    default:
        if (func_080E00(0x6B10) & 8) {
            func_019028(4, 0);
        }
        break;
    }

    func_019CF0();
    if (D_001EB914 != 0 &&
        (D_003157B0.mode == 0 || D_003157B0.mode == D_001EB918)) {
        --D_001EB914;
    }

    if (D_001EB914 == 0) {
        func_0A07D0(0, 0xC0000000U, 32, 32, 3, 0);
    }

    func_0B6E30();
    func_028540();
    D_001EB910 = func_0013D8();
}
