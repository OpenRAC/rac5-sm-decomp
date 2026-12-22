/* RAC5 role
 * Symbol: func_096168
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the setup function of the current menu mode.
 * Evidence: It calls func_0ADF20 (ResetWeaponGridView), func_0A5970
 *   (OpenSelectionGrid), func_097F30 (ResetOverlayView), func_0A6CD8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x096168; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x096168 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_0019A1C0;
extern const ModeCallbacks D_0011D08C[];

typedef struct { float f[4]; } Vec4;
extern float D_0010D17C, D_0010D180;
extern Vec4 D_0019A210;
extern void func_09EC48(float, float);
extern void func_09EC60(Vec4 *);

extern void func_09E328(void);
extern void func_09ED48(void);
extern void func_0ADF20(void);
extern void func_09BB98(void);
extern void func_0A33A0(void);
extern void func_0A39A0(void);
extern void func_099B88(void);
extern void func_09A3F8(void);
extern void func_0AA350(void);
extern void func_0A5970(void);
extern void func_0AE678(void);
extern void func_0AED88(void);
extern void func_0AF820(void);
extern void func_0AFBA8(void);
extern void func_097F30(void);
extern void func_098940(void);
extern void func_09D1F8(void);
extern void func_09D2C8(void);
extern void func_09DC90(void);
extern void func_09FAF8(void);
extern void func_0A35F8(void);
extern void func_09DFE0(void);
extern void func_0A2CF8(void);
extern void func_0A3750(void);
extern void func_09D708(void);
extern void func_0A5C18(void);
extern void func_0A6180(void);
extern void func_0A6CD8(void);
extern void func_0A8240(void);
extern void func_0A8990(void);
extern void func_0ABEC0(void);
extern void func_09E810(void);
extern void func_0B00F8(void);
extern void func_09C4F0(void);
extern void func_09A4B0(void);
extern void func_0EE688(void);

void func_096168(void)
{
    unsigned int mode = D_0019A1C0;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_0011D08C))->enter();
        return;
    }

    switch (mode) {
    case 3:
        func_09E328();
        break;
    case 2:
        func_09EC48(D_0010D17C, D_0010D180);
        func_09EC60(&D_0019A210);
        func_09ED48();
        break;
    case 4:
        func_0ADF20();
        break;
    case 5:
        func_09BB98();
        break;
    case 6:
        func_0A33A0();
        break;
    case 1:
        func_0A39A0();
        break;
    case 7:
        func_099B88();
        break;
    case 8:
        func_09A3F8();
        break;
    case 9:
    case 18:
        func_0AA350();
        break;
    case 10:
        func_0A5970();
        break;
    case 11:
        func_0AE678();
        break;
    case 21:
        func_0AED88();
        break;
    case 22:
        func_0AF820();
        break;
    case 24:
        func_0AFBA8();
        break;
    case 12:
        func_097F30();
        break;
    case 20:
        func_098940();
        break;
    case 13:
        func_09D1F8();
        break;
    case 26:
        func_09D2C8();
        break;
    case 27:
        func_09DC90();
        break;
    case 56:
        func_09FAF8();
        break;
    case 34:
        func_0A35F8();
        break;
    case 35:
        func_09DFE0();
        break;
    case 38:
        func_0A2CF8();
        break;
    case 37:
        func_0A3750();
        break;
    case 28:
        func_09D708();
        break;
    case 29:
        func_0A5C18();
        break;
    case 30:
        func_0A6180();
        break;
    case 31:
        func_0A6CD8();
        break;
    case 32:
        func_0A8240();
        break;
    case 33:
        func_0A8990();
        break;
    case 14:
        func_0ABEC0();
        break;
    case 15:
        func_09E810();
        break;
    case 19:
        func_0B00F8();
        break;
    case 16:
        func_09C4F0();
        break;
    case 17:
        func_09A4B0();
        break;
    case 36:
        func_0EE688();
        break;
    }
}
