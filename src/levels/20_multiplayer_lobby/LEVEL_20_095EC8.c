/* RAC5 role
 * Symbol: func_095EC8
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the teardown function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x095EC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x095EC8 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_0019A1C0;
extern const ModeCallbacks D_0011D08C[];

extern void func_0A4EC0(void);
extern void func_09ED40(void);
extern void func_0AE108(void);
extern void func_09BCA8(void);
extern void func_0A3460(void);
extern void func_099BB8(void);
extern void func_09A428(void);
extern void func_0AA9F8(void);
extern void func_0A5B50(void);
extern void func_0AECC0(void);
extern void func_0AF268(void);
extern void func_0AF840(void);
extern void func_0AFBC8(void);
extern void func_098140(void);
extern void func_098FE8(void);
extern void func_09D240(void);
extern void func_09D2E8(void);
extern void func_09DD60(void);
extern void func_09FC78(void);
extern void func_0A3628(void);
extern void func_09E058(void);
extern void func_0A2D28(void);
extern void func_0A3758(void);
extern void func_09D7F8(void);
extern void func_0A5C38(void);
extern void func_0A61D0(void);
extern void func_0A6EB0(void);
extern void func_0A8398(void);
extern void func_0A89F0(void);
extern void func_0AC428(void);
extern void func_09E930(void);
extern void func_0B0120(void);
extern void func_09CEA8(void);
extern void func_09A4D0(void);
extern void func_0EE700(void);

void func_095EC8(void)
{
    unsigned int mode = D_0019A1C0;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_0011D08C))->leave();
        return;
    }

    switch (mode) {
    case 1:
        func_0A4EC0();
        break;
    case 2:
        func_09ED40();
        break;
    case 4:
        func_0AE108();
        break;
    case 5:
        func_09BCA8();
        break;
    case 6:
        func_0A3460();
        break;
    case 7:
        func_099BB8();
        break;
    case 8:
        func_09A428();
        break;
    case 9:
    case 18:
        func_0AA9F8();
        break;
    case 10:
        func_0A5B50();
        break;
    case 11:
        func_0AECC0();
        break;
    case 21:
        func_0AF268();
        break;
    case 22:
        func_0AF840();
        break;
    case 24:
        func_0AFBC8();
        break;
    case 12:
        func_098140();
        break;
    case 20:
        func_098FE8();
        break;
    case 13:
        func_09D240();
        break;
    case 26:
        func_09D2E8();
        break;
    case 27:
        func_09DD60();
        break;
    case 56:
        func_09FC78();
        break;
    case 34:
        func_0A3628();
        break;
    case 35:
        func_09E058();
        break;
    case 38:
        func_0A2D28();
        break;
    case 37:
        func_0A3758();
        break;
    case 28:
        func_09D7F8();
        break;
    case 29:
        func_0A5C38();
        break;
    case 30:
        func_0A61D0();
        break;
    case 31:
        func_0A6EB0();
        break;
    case 32:
        func_0A8398();
        break;
    case 33:
        func_0A89F0();
        break;
    case 14:
        func_0AC428();
        break;
    case 15:
        func_09E930();
        break;
    case 19:
        func_0B0120();
        break;
    case 16:
        func_09CEA8();
        break;
    case 17:
        func_09A4D0();
        break;
    case 36:
        func_0EE700();
        break;
    }
}
