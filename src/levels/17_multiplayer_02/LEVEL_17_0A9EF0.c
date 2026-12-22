/* RAC5 role
 * Symbol: func_0A9EF0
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
 * Evidence: D_00267C70 holds the mode at 0x10 and D_001ADFE4 is the table
 *   with 20-byte entries. func_07A078 filters the buttons with mask 0x6B10,
 *   func_0C1E98 is the item grid screen (the same as the routine at LEVEL_03
 *   0x0D3048) and func_094660 receives a color with alpha 0xFF or 0xC0.
 *   D_0019E094 is the delay and D_0019E098 the expected mode. SND_LevelUpdate
 *   has an int result here because it ends with SND_Update, which returns one.
 *   The names of most screens are not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A9EF0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A9EF0 */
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

extern Scene D_00267C70;
extern unsigned char D_0019E085;
extern Obj D_0019E0B0, D_0019E0D8;
extern int D_0019E094, D_0019E098;
extern float D_0019E090;
extern ModeEntry D_001ADFE4[];

extern void func_079670(void);
extern void func_08E640(void);
extern unsigned int func_0AB560(void);
extern unsigned int func_07A078(int, int);
extern void func_0C5370(unsigned int);
extern void func_0C5348(void);
extern void func_0A0880(Obj *);
extern void func_0C6308(unsigned int);
extern void func_0C9B58(void);
extern void func_0FA1C8(void);
extern void func_110FD8(void);
extern void func_1106C0(void);
extern void func_096858(unsigned int);
extern void func_096848(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern int func_0A9ED8(void);
extern char *func_079E30(int);
extern int func_079F40(int);
extern void func_0B9260(int, int);
extern void func_0B3388(void);
extern void func_0B3EE0(void);
extern void func_0C1E98(void);
extern void func_0B01D8(void);
extern void func_0B8008(void);
extern void func_0AE0D8(void);
extern void func_0AEC58(void);
extern void func_0BE8F0(void);
extern void func_0B9F90(void);
extern void func_0C3188(void);
extern void func_0C46E0(void);
extern void func_0C4978(void);
extern void func_0C4CF0(void);
extern void func_0AC030(void);
extern void func_0AD298(void);
extern void func_0B20E0(void);
extern void func_0B2320(void);
extern void func_0B29F0(void);
extern void func_0B4328(void);
extern void func_0B8540(void);
extern void func_0B2F78(void);
extern void func_0B7CC8(void);
extern void func_0B86C8(void);
extern void func_0B24A0(void);
extern void func_0BAC70(void);
extern void func_0BADF0(void);
extern void func_0BB610(void);
extern void func_0BCEA0(void);
extern void func_0BD6A8(void);
extern void func_0C0898(void);
extern void func_0B34F8(void);
extern void func_0C4EE8(void);
extern void func_0B1670(void);
extern void func_0AF620(void);
extern void func_118C30(void);
extern void func_018518(int, int);
extern void func_0194E0(void);
extern void func_094660(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0AAE78(void);
extern void func_027530(void);
extern float func_000FD0(void);
extern unsigned int func_0AA360(void);

static __inline__ ModeEntry *GetEntry(int mode)
{
    return &D_001ADFE4[mode];
}

void func_0A9EF0(void)
{
    unsigned int input;

    if (!D_0019E085) {
        return;
    }

    func_079670();
    func_08E640();
    input = func_07A078(0x6B10, func_0AB560());
    func_0C5370(input);
    func_0C5348();
    func_0A0880(&D_0019E0B0);
    func_0A0880(&D_0019E0D8);
    func_0C6308(input);
    func_0C9B58();
    func_0FA1C8();
    func_110FD8();
    func_1106C0();
    func_096858(0xFFFFFFFF);
    func_096848(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    if (D_00267C70.mode >= 39 && D_00267C70.mode <= 53) {
        if (func_0A9ED8()) {
            GetEntry(D_00267C70.mode)->update();
        }
    } else {
        switch (D_00267C70.mode) {
        case 1: {
            char *pad = func_079E30(0xB82);
            int buttons = func_079F40(0x82);

            func_0B9260((int)pad, buttons);
            break;
        }
        case 3:
            func_0B3388();
            break;
        case 2:
            func_0B3EE0();
            break;
        case 4:
            func_0C1E98();
            break;
        case 5:
            func_0B01D8();
            break;
        case 6:
            func_0B8008();
            break;
        case 7:
            func_0AE0D8();
            break;
        case 8:
            func_0AEC58();
            break;
        case 9:
        case 18:
            func_0BE8F0();
            break;
        case 10:
            func_0B9F90();
            break;
        case 11:
            func_0C3188();
            break;
        case 21:
            func_0C46E0();
            break;
        case 22:
            func_0C4978();
            break;
        case 24:
            func_0C4CF0();
            break;
        case 12:
            func_0AC030();
            break;
        case 20:
            func_0AD298();
            break;
        case 13:
            func_0B20E0();
            break;
        case 26:
            func_0B2320();
            break;
        case 27:
            func_0B29F0();
            break;
        case 56:
            func_0B4328();
            break;
        case 34:
            func_0B8540();
            break;
        case 35:
            func_0B2F78();
            break;
        case 38:
            func_0B7CC8();
            break;
        case 37:
            func_0B86C8();
            break;
        case 28:
            func_0B24A0();
            break;
        case 29:
            func_0BAC70();
            break;
        case 30:
            func_0BADF0();
            break;
        case 31:
            func_0BB610();
            break;
        case 32:
            func_0BCEA0();
            break;
        case 33:
            func_0BD6A8();
            break;
        case 14:
            func_0C0898();
            break;
        case 15:
            func_0B34F8();
            break;
        case 19:
            func_0C4EE8();
            break;
        case 16:
            func_0B1670();
            break;
        case 17:
            func_0AF620();
            break;
        case 36:
            func_118C30();
            break;
        default:
            if (func_079F40(0x6B10) & 8) {
                func_018518(4, 0);
            }
            break;
        }
    }

    func_0194E0();
    if (D_0019E094 != 0 &&
        (D_00267C70.mode == 0 || D_00267C70.mode == D_0019E098)) {
        --D_0019E094;
    }

    if (D_0019E094 == 0) {
        if (func_0AA360() == 36) {
            func_094660(0, 0xFF000000U, 32, 32, 3, 0);
        } else {
            func_094660(0, 0xC0000000U, 32, 32, 3, 0);
        }
    }

    func_0AAE78();
    func_027530();
    D_0019E090 = func_000FD0();
}
