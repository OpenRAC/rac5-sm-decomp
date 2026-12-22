/* RAC5 role
 * Symbol: func_094EE0
 * Name: UpdateOverlayScreens
 * Kind: descriptive
 * Subsystem: Multiplayer / Overlay screens
 * Confidence: medium
 * Behavior: Does nothing while the overlay is off. Otherwise it reads the
 *   pressed buttons, runs the shared updates and then the update of the one
 *   screen that belongs to the current mode; modes 39 to 53 use a table of
 *   update functions, and modes without a screen can be left with one button.
 *   Afterwards it counts a delay down while the mode is unset or the expected
 *   one, draws a full-screen fade when the delay is over, and stores the
 *   current time value.
 * Evidence: D_0019A1B0 holds the mode at 0x10 and D_0011D08C is the table
 *   with 20-byte entries. func_067270 filters the buttons with mask 0x6B10,
 *   func_0ACE88 is the item grid screen (the same as the routine at LEVEL_03
 *   0x0D3048) and func_07F860 receives a color with alpha 0xFF or 0xC0.
 *   D_0010D174 is the delay and D_0010D178 the expected mode. SND_LevelUpdate
 *   has an int result here because it ends with SND_Update, which returns one.
 *   The names of most screens are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x094EE0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x094EE0 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct Obj Obj;
typedef struct Matrix Matrix;

typedef struct {
    unsigned int field00;
    void (*update)(void);
    unsigned int fields08[3];
} ModeEntry;

extern Scene D_0019A1B0;
extern unsigned char D_0010D165;
extern Obj D_0010D190, D_0010D1B8;
extern int D_0010D174, D_0010D178;
extern float D_0010D170;
extern ModeEntry D_0011D08C[];

extern void func_066868(void);
extern void func_079A50(void);
extern unsigned int func_096550(void);
extern unsigned int func_067270(int, int);
extern void func_0B0360(unsigned int);
extern void func_0B0338(void);
extern void func_08BA80(Obj *);
extern void func_0B12F8(unsigned int);
extern void func_0B4B48(void);
extern void func_0D3A18(void);
extern void func_0E4848(void);
extern void func_0E3F30(void);
extern void func_081A58(unsigned int);
extern void func_081A48(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern int func_094EC8(void);
extern char *func_067028(int);
extern int func_067138(int);
extern void func_0A4250(int, int);
extern void func_09E378(void);
extern void func_09EED0(void);
extern void func_0ACE88(void);
extern void func_09B1C8(void);
extern void func_0A2FF8(void);
extern void func_0990C8(void);
extern void func_099C48(void);
extern void func_0A98E0(void);
extern void func_0A4F80(void);
extern void func_0AE178(void);
extern void func_0AF6D0(void);
extern void func_0AF968(void);
extern void func_0AFCE0(void);
extern void func_097020(void);
extern void func_098288(void);
extern void func_09D0D0(void);
extern void func_09D310(void);
extern void func_09D9E0(void);
extern void func_09F318(void);
extern void func_0A3530(void);
extern void func_09DF68(void);
extern void func_0A2CB8(void);
extern void func_0A36B8(void);
extern void func_09D490(void);
extern void func_0A5C60(void);
extern void func_0A5DE0(void);
extern void func_0A6600(void);
extern void func_0A7E90(void);
extern void func_0A8698(void);
extern void func_0AB888(void);
extern void func_09E4E8(void);
extern void func_0AFED8(void);
extern void func_09C660(void);
extern void func_09A610(void);
extern void func_0EB660(void);
extern void func_016950(int, int);
extern void func_017918(void);
extern void func_07F860(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_095E68(void);
extern void func_0246B8(void);
extern float func_000F90(void);
extern unsigned int func_095350(void);

static __inline__ ModeEntry *GetEntry(int mode)
{
    return &D_0011D08C[mode];
}

void func_094EE0(void)
{
    unsigned int input;

    if (!D_0010D165) {
        return;
    }

    func_066868();
    func_079A50();
    input = func_067270(0x6B10, func_096550());
    func_0B0360(input);
    func_0B0338();
    func_08BA80(&D_0010D190);
    func_08BA80(&D_0010D1B8);
    func_0B12F8(input);
    func_0B4B48();
    func_0D3A18();
    func_0E4848();
    func_0E3F30();
    func_081A58(0xFFFFFFFF);
    func_081A48(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    if (D_0019A1B0.mode >= 39 && D_0019A1B0.mode <= 53) {
        if (func_094EC8()) {
            GetEntry(D_0019A1B0.mode)->update();
        }
    } else {
        switch (D_0019A1B0.mode) {
        case 1: {
            char *pad = func_067028(0xB82);
            int buttons = func_067138(0x82);

            func_0A4250((int)pad, buttons);
            break;
        }
        case 3:
            func_09E378();
            break;
        case 2:
            func_09EED0();
            break;
        case 4:
            func_0ACE88();
            break;
        case 5:
            func_09B1C8();
            break;
        case 6:
            func_0A2FF8();
            break;
        case 7:
            func_0990C8();
            break;
        case 8:
            func_099C48();
            break;
        case 9:
        case 18:
            func_0A98E0();
            break;
        case 10:
            func_0A4F80();
            break;
        case 11:
            func_0AE178();
            break;
        case 21:
            func_0AF6D0();
            break;
        case 22:
            func_0AF968();
            break;
        case 24:
            func_0AFCE0();
            break;
        case 12:
            func_097020();
            break;
        case 20:
            func_098288();
            break;
        case 13:
            func_09D0D0();
            break;
        case 26:
            func_09D310();
            break;
        case 27:
            func_09D9E0();
            break;
        case 56:
            func_09F318();
            break;
        case 34:
            func_0A3530();
            break;
        case 35:
            func_09DF68();
            break;
        case 38:
            func_0A2CB8();
            break;
        case 37:
            func_0A36B8();
            break;
        case 28:
            func_09D490();
            break;
        case 29:
            func_0A5C60();
            break;
        case 30:
            func_0A5DE0();
            break;
        case 31:
            func_0A6600();
            break;
        case 32:
            func_0A7E90();
            break;
        case 33:
            func_0A8698();
            break;
        case 14:
            func_0AB888();
            break;
        case 15:
            func_09E4E8();
            break;
        case 19:
            func_0AFED8();
            break;
        case 16:
            func_09C660();
            break;
        case 17:
            func_09A610();
            break;
        case 36:
            func_0EB660();
            break;
        default:
            if (func_067138(0x6B10) & 8) {
                func_016950(4, 0);
            }
            break;
        }
    }

    func_017918();
    if (D_0010D174 != 0 &&
        (D_0019A1B0.mode == 0 || D_0019A1B0.mode == D_0010D178)) {
        --D_0010D174;
    }

    if (D_0010D174 == 0) {
        if (func_095350() == 36) {
            func_07F860(0, 0xFF000000U, 32, 32, 3, 0);
        } else {
            func_07F860(0, 0xC0000000U, 32, 32, 3, 0);
        }
    }

    func_095E68();
    func_0246B8();
    D_0010D170 = func_000F90();
}
