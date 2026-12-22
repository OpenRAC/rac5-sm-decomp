/* RAC5 role
 * Symbol: func_0AA9B0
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
 * Evidence: D_00276970 holds the mode at 0x10 and D_001BA9EC is the table
 *   with 20-byte entries. func_079600 filters the buttons with mask 0x6B10,
 *   func_0C2958 is the item grid screen (the same as the routine at LEVEL_03
 *   0x0D3048) and func_095168 receives a color with alpha 0xFF or 0xC0.
 *   D_001AAA94 is the delay and D_001AAA98 the expected mode. SND_LevelUpdate
 *   has an int result here because it ends with SND_Update, which returns one.
 *   The names of most screens are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AA9B0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AA9B0 */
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

extern Scene D_00276970;
extern unsigned char D_001AAA85;
extern Obj D_001AAAB0, D_001AAAD8;
extern int D_001AAA94, D_001AAA98;
extern float D_001AAA90;
extern ModeEntry D_001BA9EC[];

extern void func_078BF8(void);
extern void func_08F148(void);
extern unsigned int func_0AC020(void);
extern unsigned int func_079600(int, int);
extern void func_0C5E30(unsigned int);
extern void func_0C5E08(void);
extern void func_0A1388(Obj *);
extern void func_0C6DC8(unsigned int);
extern void func_0CA618(void);
extern void func_0FABB8(void);
extern void func_111A60(void);
extern void func_111148(void);
extern void func_097360(unsigned int);
extern void func_097350(unsigned int);
extern int SND_LevelUpdate__FPC7MATRIX4T0(const Matrix *, const Matrix *);
extern int func_0AA998(void);
extern char *func_0793B8(int);
extern int func_0794C8(int);
extern void func_0B9D20(int, int);
extern void func_0B3E48(void);
extern void func_0B49A0(void);
extern void func_0C2958(void);
extern void func_0B0C98(void);
extern void func_0B8AC8(void);
extern void func_0AEB98(void);
extern void func_0AF718(void);
extern void func_0BF3B0(void);
extern void func_0BAA50(void);
extern void func_0C3C48(void);
extern void func_0C51A0(void);
extern void func_0C5438(void);
extern void func_0C57B0(void);
extern void func_0ACAF0(void);
extern void func_0ADD58(void);
extern void func_0B2BA0(void);
extern void func_0B2DE0(void);
extern void func_0B34B0(void);
extern void func_0B4DE8(void);
extern void func_0B9000(void);
extern void func_0B3A38(void);
extern void func_0B8788(void);
extern void func_0B9188(void);
extern void func_0B2F60(void);
extern void func_0BB730(void);
extern void func_0BB8B0(void);
extern void func_0BC0D0(void);
extern void func_0BD960(void);
extern void func_0BE168(void);
extern void func_0C1358(void);
extern void func_0B3FB8(void);
extern void func_0C59A8(void);
extern void func_0B2130(void);
extern void func_0B00E0(void);
extern void func_1192B8(void);
extern void func_018B98(int, int);
extern void func_019B60(void);
extern void func_095168(int, unsigned int, unsigned char, unsigned char, unsigned char, int);
extern void func_0AB938(void);
extern void func_027BB0(void);
extern float func_000FD0(void);
extern unsigned int func_0AAE20(void);

static __inline__ ModeEntry *GetEntry(int mode)
{
    return &D_001BA9EC[mode];
}

void func_0AA9B0(void)
{
    unsigned int input;

    if (!D_001AAA85) {
        return;
    }

    func_078BF8();
    func_08F148();
    input = func_079600(0x6B10, func_0AC020());
    func_0C5E30(input);
    func_0C5E08();
    func_0A1388(&D_001AAAB0);
    func_0A1388(&D_001AAAD8);
    func_0C6DC8(input);
    func_0CA618();
    func_0FABB8();
    func_111A60();
    func_111148();
    func_097360(0xFFFFFFFF);
    func_097350(0xFFFFFFFF);
    SND_LevelUpdate__FPC7MATRIX4T0(0, 0);

    if (D_00276970.mode >= 39 && D_00276970.mode <= 53) {
        if (func_0AA998()) {
            GetEntry(D_00276970.mode)->update();
        }
    } else {
        switch (D_00276970.mode) {
        case 1: {
            char *pad = func_0793B8(0xB82);
            int buttons = func_0794C8(0x82);

            func_0B9D20((int)pad, buttons);
            break;
        }
        case 3:
            func_0B3E48();
            break;
        case 2:
            func_0B49A0();
            break;
        case 4:
            func_0C2958();
            break;
        case 5:
            func_0B0C98();
            break;
        case 6:
            func_0B8AC8();
            break;
        case 7:
            func_0AEB98();
            break;
        case 8:
            func_0AF718();
            break;
        case 9:
        case 18:
            func_0BF3B0();
            break;
        case 10:
            func_0BAA50();
            break;
        case 11:
            func_0C3C48();
            break;
        case 21:
            func_0C51A0();
            break;
        case 22:
            func_0C5438();
            break;
        case 24:
            func_0C57B0();
            break;
        case 12:
            func_0ACAF0();
            break;
        case 20:
            func_0ADD58();
            break;
        case 13:
            func_0B2BA0();
            break;
        case 26:
            func_0B2DE0();
            break;
        case 27:
            func_0B34B0();
            break;
        case 56:
            func_0B4DE8();
            break;
        case 34:
            func_0B9000();
            break;
        case 35:
            func_0B3A38();
            break;
        case 38:
            func_0B8788();
            break;
        case 37:
            func_0B9188();
            break;
        case 28:
            func_0B2F60();
            break;
        case 29:
            func_0BB730();
            break;
        case 30:
            func_0BB8B0();
            break;
        case 31:
            func_0BC0D0();
            break;
        case 32:
            func_0BD960();
            break;
        case 33:
            func_0BE168();
            break;
        case 14:
            func_0C1358();
            break;
        case 15:
            func_0B3FB8();
            break;
        case 19:
            func_0C59A8();
            break;
        case 16:
            func_0B2130();
            break;
        case 17:
            func_0B00E0();
            break;
        case 36:
            func_1192B8();
            break;
        default:
            if (func_0794C8(0x6B10) & 8) {
                func_018B98(4, 0);
            }
            break;
        }
    }

    func_019B60();
    if (D_001AAA94 != 0 &&
        (D_00276970.mode == 0 || D_00276970.mode == D_001AAA98)) {
        --D_001AAA94;
    }

    if (D_001AAA94 == 0) {
        if (func_0AAE20() == 36) {
            func_095168(0, 0xFF000000U, 32, 32, 3, 0);
        } else {
            func_095168(0, 0xC0000000U, 32, 32, 3, 0);
        }
    }

    func_0AB938();
    func_027BB0();
    D_001AAA90 = func_000FD0();
}
