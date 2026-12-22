/* RAC5 role
 * Symbol: func_0AB510
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the setup function of the current menu mode.
 * Evidence: It calls func_0C32C8 (ResetWeaponGridView), func_0BAD18
 *   (OpenSelectionGrid), func_0AD2D8 (ResetOverlayView), func_0BC080
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AB510; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AB510 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276B00;
extern const ModeCallbacks D_001BBB64[];

typedef struct { float f[4]; } Vec4;
extern float D_001ABC1C, D_001ABC20;
extern Vec4 D_00276B50;
extern void func_0B3FF0(float, float);
extern void func_0B4008(Vec4 *);

extern void func_0B36D0(void);
extern void func_0B40F0(void);
extern void func_0C32C8(void);
extern void func_0B0F40(void);
extern void func_0B8748(void);
extern void func_0B8D48(void);
extern void func_0AEF30(void);
extern void func_0AF7A0(void);
extern void func_0BF6F8(void);
extern void func_0BAD18(void);
extern void func_0C3A20(void);
extern void func_0C4130(void);
extern void func_0C4BC8(void);
extern void func_0C4F50(void);
extern void func_0AD2D8(void);
extern void func_0ADCE8(void);
extern void func_0B25A0(void);
extern void func_0B2670(void);
extern void func_0B3038(void);
extern void func_0B4EA0(void);
extern void func_0B89A0(void);
extern void func_0B3388(void);
extern void func_0B80A0(void);
extern void func_0B8AF8(void);
extern void func_0B2AB0(void);
extern void func_0BAFC0(void);
extern void func_0BB528(void);
extern void func_0BC080(void);
extern void func_0BD5E8(void);
extern void func_0BDD38(void);
extern void func_0C1268(void);
extern void func_0B3BB8(void);
extern void func_0C54A0(void);
extern void func_0B1898(void);
extern void func_0AF858(void);
extern void func_11CC50(void);

void func_0AB510(void)
{
    unsigned int mode = D_00276B00;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BBB64))->enter();
        return;
    }

    switch (mode) {
    case 3:
        func_0B36D0();
        break;
    case 2:
        func_0B3FF0(D_001ABC1C, D_001ABC20);
        func_0B4008(&D_00276B50);
        func_0B40F0();
        break;
    case 4:
        func_0C32C8();
        break;
    case 5:
        func_0B0F40();
        break;
    case 6:
        func_0B8748();
        break;
    case 1:
        func_0B8D48();
        break;
    case 7:
        func_0AEF30();
        break;
    case 8:
        func_0AF7A0();
        break;
    case 9:
    case 18:
        func_0BF6F8();
        break;
    case 10:
        func_0BAD18();
        break;
    case 11:
        func_0C3A20();
        break;
    case 21:
        func_0C4130();
        break;
    case 22:
        func_0C4BC8();
        break;
    case 24:
        func_0C4F50();
        break;
    case 12:
        func_0AD2D8();
        break;
    case 20:
        func_0ADCE8();
        break;
    case 13:
        func_0B25A0();
        break;
    case 26:
        func_0B2670();
        break;
    case 27:
        func_0B3038();
        break;
    case 56:
        func_0B4EA0();
        break;
    case 34:
        func_0B89A0();
        break;
    case 35:
        func_0B3388();
        break;
    case 38:
        func_0B80A0();
        break;
    case 37:
        func_0B8AF8();
        break;
    case 28:
        func_0B2AB0();
        break;
    case 29:
        func_0BAFC0();
        break;
    case 30:
        func_0BB528();
        break;
    case 31:
        func_0BC080();
        break;
    case 32:
        func_0BD5E8();
        break;
    case 33:
        func_0BDD38();
        break;
    case 14:
        func_0C1268();
        break;
    case 15:
        func_0B3BB8();
        break;
    case 19:
        func_0C54A0();
        break;
    case 16:
        func_0B1898();
        break;
    case 17:
        func_0AF858();
        break;
    case 36:
        func_11CC50();
        break;
    }
}
