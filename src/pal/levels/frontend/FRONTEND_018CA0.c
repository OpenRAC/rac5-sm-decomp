/* RAC5 role
 * Symbol: func_018CA0
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_0212B0 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019E18
 */
struct S;

extern unsigned int D_00030424;
extern char *D_000304A4;
extern int D_000304A8;

extern int func_0207B0(int unused);
extern unsigned char func_0212B0(unsigned int slot);
extern int func_0205B8(int unused);
extern int func_0208A8(int unused);
extern int func_0208C8(void);
extern char *func_01F778(int key);
extern void func_022988(struct S *menu, int state);
extern void func_0229A0(int *menu, int state);
extern void func_0229D0(int *menu);

void func_018CA0(int *menu)
{
    unsigned status;

    if (func_0207B0(0) == 0) {
        func_0229D0(menu);
        return;
    }

    status = func_0212B0(D_00030424);
    if (func_0205B8(1)) {
        func_022988((struct S *)menu, 0x1c);
        return;
    }

    if (func_0208A8(0) == 0) {
        char *label = func_01F778(0x1aaa);
        D_000304A4 = label;
        D_000304A8 = 30;
        func_0229A0(menu, 6);
        return;
    }
    if (func_0208C8() != 0) {
        char *label = func_01F778(0x1aad);
        D_000304A4 = label;
        D_000304A8 = 30;
        func_0229A0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0229A0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_000304A4 = func_01F778(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0212B0(slot) == 1)
                has_save = 1;
        }
        D_000304A8 = has_save ? 29 : 30;
        func_0229A0(menu, 6);
        break;
    }
    default:
        func_0229D0(menu);
        break;
    }
}
