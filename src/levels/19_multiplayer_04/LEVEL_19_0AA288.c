/* RAC5 role
 * Symbol: func_0AA288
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
 * Evidence: D_00276AF0 holds the mode at 0x10 and D_001BBB64 is the table
 *   with 20-byte entries. func_079AE8 filters the buttons with mask 0x6B10,
 *   func_0C2230 is the item grid screen (the same as the routine at LEVEL_03
 *   0x0D3048) and func_0949F8 receives a color with alpha 0xFF or 0xC0.
 *   D_001ABC14 is the delay and D_001ABC18 the expected mode. SND_LevelUpdate
 *   has an int result here because it ends with SND_Update, which returns one.
 *   The names of most screens are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AA288; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AA288 */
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

extern Scene D_00276AF0;
extern unsigned char D_001ABC05;
extern Obj D_001ABC30, D_001ABC58;
extern int D_001ABC14, D_001ABC18;
extern float D_001ABC10;
extern ModeEntry D_001BBB64[];

extern void func_0790E0(void);
extern void func_08E9E0(void);
extern unsigned int func_0AB8F8(void);
extern unsigned int func_079AE8(int, int);
extern void func_0C5708(unsigned int);
extern void func_0C56E0(void);
extern void func_0A0C18(Obj *);
extern void func_0C66A0(unsigned int);
extern void func_0C9EF0(void);
extern void func_0FADE0(void);
extern void func_112100(void);
extern void func_1117E8(void);
extern void func_096BF0(unsigned int);
extern void func_096BE0(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern int func_0AA270(void);
extern char *func_0798A0(int);
extern int func_0799B0(int);
extern void func_0B95F8(int, int);
extern void func_0B3720(void);
extern void func_0B4278(void);
extern void func_0C2230(void);
extern void func_0B0570(void);
extern void func_0B83A0(void);
extern void func_0AE470(void);
extern void func_0AEFF0(void);
extern void func_0BEC88(void);
extern void func_0BA328(void);
extern void func_0C3520(void);
extern void func_0C4A78(void);
extern void func_0C4D10(void);
extern void func_0C5088(void);
extern void func_0AC3C8(void);
extern void func_0AD630(void);
extern void func_0B2478(void);
extern void func_0B26B8(void);
extern void func_0B2D88(void);
extern void func_0B46C0(void);
extern void func_0B88D8(void);
extern void func_0B3310(void);
extern void func_0B8060(void);
extern void func_0B8A60(void);
extern void func_0B2838(void);
extern void func_0BB008(void);
extern void func_0BB188(void);
extern void func_0BB9A8(void);
extern void func_0BD238(void);
extern void func_0BDA40(void);
extern void func_0C0C30(void);
extern void func_0B3890(void);
extern void func_0C5280(void);
extern void func_0B1A08(void);
extern void func_0AF9B8(void);
extern void func_119C28(void);
extern void func_018898(int, int);
extern void func_019860(void);
extern void func_0949F8(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0AB210(void);
extern void func_027758(void);
extern float func_000FD0(void);
extern unsigned int func_0AA6F8(void);

static __inline__ ModeEntry *GetEntry(int mode)
{
    return &D_001BBB64[mode];
}

void func_0AA288(void)
{
    unsigned int input;

    if (!D_001ABC05) {
        return;
    }

    func_0790E0();
    func_08E9E0();
    input = func_079AE8(0x6B10, func_0AB8F8());
    func_0C5708(input);
    func_0C56E0();
    func_0A0C18(&D_001ABC30);
    func_0A0C18(&D_001ABC58);
    func_0C66A0(input);
    func_0C9EF0();
    func_0FADE0();
    func_112100();
    func_1117E8();
    func_096BF0(0xFFFFFFFF);
    func_096BE0(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    if (D_00276AF0.mode >= 39 && D_00276AF0.mode <= 53) {
        if (func_0AA270()) {
            GetEntry(D_00276AF0.mode)->update();
        }
    } else {
        switch (D_00276AF0.mode) {
        case 1: {
            char *pad = func_0798A0(0xB82);
            int buttons = func_0799B0(0x82);

            func_0B95F8((int)pad, buttons);
            break;
        }
        case 3:
            func_0B3720();
            break;
        case 2:
            func_0B4278();
            break;
        case 4:
            func_0C2230();
            break;
        case 5:
            func_0B0570();
            break;
        case 6:
            func_0B83A0();
            break;
        case 7:
            func_0AE470();
            break;
        case 8:
            func_0AEFF0();
            break;
        case 9:
        case 18:
            func_0BEC88();
            break;
        case 10:
            func_0BA328();
            break;
        case 11:
            func_0C3520();
            break;
        case 21:
            func_0C4A78();
            break;
        case 22:
            func_0C4D10();
            break;
        case 24:
            func_0C5088();
            break;
        case 12:
            func_0AC3C8();
            break;
        case 20:
            func_0AD630();
            break;
        case 13:
            func_0B2478();
            break;
        case 26:
            func_0B26B8();
            break;
        case 27:
            func_0B2D88();
            break;
        case 56:
            func_0B46C0();
            break;
        case 34:
            func_0B88D8();
            break;
        case 35:
            func_0B3310();
            break;
        case 38:
            func_0B8060();
            break;
        case 37:
            func_0B8A60();
            break;
        case 28:
            func_0B2838();
            break;
        case 29:
            func_0BB008();
            break;
        case 30:
            func_0BB188();
            break;
        case 31:
            func_0BB9A8();
            break;
        case 32:
            func_0BD238();
            break;
        case 33:
            func_0BDA40();
            break;
        case 14:
            func_0C0C30();
            break;
        case 15:
            func_0B3890();
            break;
        case 19:
            func_0C5280();
            break;
        case 16:
            func_0B1A08();
            break;
        case 17:
            func_0AF9B8();
            break;
        case 36:
            func_119C28();
            break;
        default:
            if (func_0799B0(0x6B10) & 8) {
                func_018898(4, 0);
            }
            break;
        }
    }

    func_019860();
    if (D_001ABC14 != 0 &&
        (D_00276AF0.mode == 0 || D_00276AF0.mode == D_001ABC18)) {
        --D_001ABC14;
    }

    if (D_001ABC14 == 0) {
        if (func_0AA6F8() == 36) {
            func_0949F8(0, 0xFF000000U, 32, 32, 3, 0);
        } else {
            func_0949F8(0, 0xC0000000U, 32, 32, 3, 0);
        }
    }

    func_0AB210();
    func_027758();
    D_001ABC10 = func_000FD0();
}
