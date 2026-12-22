/* RAC5 role
 * Symbol: func_0A9988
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
 * Evidence: D_00276CF0 holds the mode at 0x10 and D_001BBE6C is the table
 *   with 20-byte entries. func_078F80 filters the buttons with mask 0x6B10,
 *   func_0C1930 is the item grid screen (the same as the routine at LEVEL_03
 *   0x0D3048) and func_094178 receives a color with alpha 0xFF or 0xC0.
 *   D_001ABF14 is the delay and D_001ABF18 the expected mode. SND_LevelUpdate
 *   has an int result here because it ends with SND_Update, which returns one.
 *   The names of most screens are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A9988; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A9988 */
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

extern Scene D_00276CF0;
extern unsigned char D_001ABF05;
extern Obj D_001ABF30, D_001ABF58;
extern int D_001ABF14, D_001ABF18;
extern float D_001ABF10;
extern ModeEntry D_001BBE6C[];

extern void func_078578(void);
extern void func_08E160(void);
extern unsigned int func_0AAFF8(void);
extern unsigned int func_078F80(int, int);
extern void func_0C4E08(unsigned int);
extern void func_0C4DE0(void);
extern void func_0A0398(Obj *);
extern void func_0C5DA0(unsigned int);
extern void func_0C95F0(void);
extern void func_0F93F0(void);
extern void func_110710(void);
extern void func_10FDF8(void);
extern void func_096370(unsigned int);
extern void func_096360(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern int func_0A9970(void);
extern char *func_078D38(int);
extern int func_078E48(int);
extern void func_0B8CF8(int, int);
extern void func_0B2E20(void);
extern void func_0B3978(void);
extern void func_0C1930(void);
extern void func_0AFC70(void);
extern void func_0B7AA0(void);
extern void func_0ADB70(void);
extern void func_0AE6F0(void);
extern void func_0BE388(void);
extern void func_0B9A28(void);
extern void func_0C2C20(void);
extern void func_0C4178(void);
extern void func_0C4410(void);
extern void func_0C4788(void);
extern void func_0ABAC8(void);
extern void func_0ACD30(void);
extern void func_0B1B78(void);
extern void func_0B1DB8(void);
extern void func_0B2488(void);
extern void func_0B3DC0(void);
extern void func_0B7FD8(void);
extern void func_0B2A10(void);
extern void func_0B7760(void);
extern void func_0B8160(void);
extern void func_0B1F38(void);
extern void func_0BA708(void);
extern void func_0BA888(void);
extern void func_0BB0A8(void);
extern void func_0BC938(void);
extern void func_0BD140(void);
extern void func_0C0330(void);
extern void func_0B2F90(void);
extern void func_0C4980(void);
extern void func_0B1108(void);
extern void func_0AF0B8(void);
extern void func_1182A8(void);
extern void func_0181E0(int, int);
extern void func_0191A8(void);
extern void func_094178(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0AA910(void);
extern void func_027160(void);
extern float func_001040(void);
extern unsigned int func_0A9DF8(void);

static __inline__ ModeEntry *GetEntry(int mode)
{
    return &D_001BBE6C[mode];
}

void func_0A9988(void)
{
    unsigned int input;

    if (!D_001ABF05) {
        return;
    }

    func_078578();
    func_08E160();
    input = func_078F80(0x6B10, func_0AAFF8());
    func_0C4E08(input);
    func_0C4DE0();
    func_0A0398(&D_001ABF30);
    func_0A0398(&D_001ABF58);
    func_0C5DA0(input);
    func_0C95F0();
    func_0F93F0();
    func_110710();
    func_10FDF8();
    func_096370(0xFFFFFFFF);
    func_096360(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    if (D_00276CF0.mode >= 39 && D_00276CF0.mode <= 53) {
        if (func_0A9970()) {
            GetEntry(D_00276CF0.mode)->update();
        }
    } else {
        switch (D_00276CF0.mode) {
        case 1: {
            char *pad = func_078D38(0xB82);
            int buttons = func_078E48(0x82);

            func_0B8CF8((int)pad, buttons);
            break;
        }
        case 3:
            func_0B2E20();
            break;
        case 2:
            func_0B3978();
            break;
        case 4:
            func_0C1930();
            break;
        case 5:
            func_0AFC70();
            break;
        case 6:
            func_0B7AA0();
            break;
        case 7:
            func_0ADB70();
            break;
        case 8:
            func_0AE6F0();
            break;
        case 9:
        case 18:
            func_0BE388();
            break;
        case 10:
            func_0B9A28();
            break;
        case 11:
            func_0C2C20();
            break;
        case 21:
            func_0C4178();
            break;
        case 22:
            func_0C4410();
            break;
        case 24:
            func_0C4788();
            break;
        case 12:
            func_0ABAC8();
            break;
        case 20:
            func_0ACD30();
            break;
        case 13:
            func_0B1B78();
            break;
        case 26:
            func_0B1DB8();
            break;
        case 27:
            func_0B2488();
            break;
        case 56:
            func_0B3DC0();
            break;
        case 34:
            func_0B7FD8();
            break;
        case 35:
            func_0B2A10();
            break;
        case 38:
            func_0B7760();
            break;
        case 37:
            func_0B8160();
            break;
        case 28:
            func_0B1F38();
            break;
        case 29:
            func_0BA708();
            break;
        case 30:
            func_0BA888();
            break;
        case 31:
            func_0BB0A8();
            break;
        case 32:
            func_0BC938();
            break;
        case 33:
            func_0BD140();
            break;
        case 14:
            func_0C0330();
            break;
        case 15:
            func_0B2F90();
            break;
        case 19:
            func_0C4980();
            break;
        case 16:
            func_0B1108();
            break;
        case 17:
            func_0AF0B8();
            break;
        case 36:
            func_1182A8();
            break;
        default:
            if (func_078E48(0x6B10) & 8) {
                func_0181E0(4, 0);
            }
            break;
        }
    }

    func_0191A8();
    if (D_001ABF14 != 0 &&
        (D_00276CF0.mode == 0 || D_00276CF0.mode == D_001ABF18)) {
        --D_001ABF14;
    }

    if (D_001ABF14 == 0) {
        if (func_0A9DF8() == 36) {
            func_094178(0, 0xFF000000U, 32, 32, 3, 0);
        } else {
            func_094178(0, 0xC0000000U, 32, 32, 3, 0);
        }
    }

    func_0AA910();
    func_027160();
    D_001ABF10 = func_001040();
}
