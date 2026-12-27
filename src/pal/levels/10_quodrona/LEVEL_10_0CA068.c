/* RAC5 role
 * Symbol: func_0CA068
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_131790 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CADF0
 */
struct S;

extern unsigned int D_00209B9C;
extern char *D_00209C24;
extern int D_00209C28;

extern int func_130C40(int unused);
extern unsigned char func_131790(unsigned int slot);
extern int func_130A58(int unused);
extern int func_130D38(int unused);
extern int func_130D58(void);
extern char *func_130310(int key);
extern void func_133548(struct S *menu, int state);
extern void func_133560(int *menu, int state);
extern void func_133590(int *menu);

void func_0CA068(int *menu)
{
    unsigned status;

    if (func_130C40(0) == 0) {
        func_133590(menu);
        return;
    }

    status = func_131790(D_00209B9C);
    if (func_130A58(1)) {
        func_133548((struct S *)menu, 0x1c);
        return;
    }

    if (func_130D38(0) == 0) {
        char *label = func_130310(0x1aaa);
        D_00209C24 = label;
        D_00209C28 = 30;
        func_133560(menu, 6);
        return;
    }
    if (func_130D58() != 0) {
        char *label = func_130310(0x1aad);
        D_00209C24 = label;
        D_00209C28 = 30;
        func_133560(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_133560(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00209C24 = func_130310(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_131790(slot) == 1)
                has_save = 1;
        }
        D_00209C28 = has_save ? 29 : 30;
        func_133560(menu, 6);
        break;
    }
    default:
        func_133590(menu);
        break;
    }
}
