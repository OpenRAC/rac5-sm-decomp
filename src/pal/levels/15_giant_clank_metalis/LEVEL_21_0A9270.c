/* RAC5 role
 * Symbol: func_0A9270
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_0F27D8 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9F48
 */
struct S;

extern unsigned int D_0015581C;
extern char *D_001558A4;
extern int D_001558A8;

extern int func_0F1CA8(int unused);
extern unsigned char func_0F27D8(unsigned int slot);
extern int func_0F1AC0(int unused);
extern int func_0F1DA0(int unused);
extern int func_0F1DC0(void);
extern char *func_0F1378(int key);
extern void func_0F4590(struct S *menu, int state);
extern void func_0F45A8(int *menu, int state);
extern void func_0F45D8(int *menu);

void func_0A9270(int *menu)
{
    unsigned status;

    if (func_0F1CA8(0) == 0) {
        func_0F45D8(menu);
        return;
    }

    status = func_0F27D8(D_0015581C);
    if (func_0F1AC0(1)) {
        func_0F4590((struct S *)menu, 0x1c);
        return;
    }

    if (func_0F1DA0(0) == 0) {
        char *label = func_0F1378(0x1aaa);
        D_001558A4 = label;
        D_001558A8 = 30;
        func_0F45A8(menu, 6);
        return;
    }
    if (func_0F1DC0() != 0) {
        char *label = func_0F1378(0x1aad);
        D_001558A4 = label;
        D_001558A8 = 30;
        func_0F45A8(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0F45A8(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001558A4 = func_0F1378(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0F27D8(slot) == 1)
                has_save = 1;
        }
        D_001558A8 = has_save ? 29 : 30;
        func_0F45A8(menu, 6);
        break;
    }
    default:
        func_0F45D8(menu);
        break;
    }
}
