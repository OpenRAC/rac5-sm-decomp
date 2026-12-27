/* RAC5 role
 * Symbol: func_0B70D8
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_10ADE0 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7DF0
 */
struct S;

extern unsigned int D_0015FF1C;
extern char *D_0015FFA4;
extern int D_0015FFA8;

extern int func_10A2B0(int unused);
extern unsigned char func_10ADE0(unsigned int slot);
extern int func_10A0C8(int unused);
extern int func_10A3A8(int unused);
extern int func_10A3C8(void);
extern char *func_109980(int key);
extern void func_10CB98(struct S *menu, int state);
extern void func_10CBB0(int *menu, int state);
extern void func_10CBE0(int *menu);

void func_0B70D8(int *menu)
{
    unsigned status;

    if (func_10A2B0(0) == 0) {
        func_10CBE0(menu);
        return;
    }

    status = func_10ADE0(D_0015FF1C);
    if (func_10A0C8(1)) {
        func_10CB98((struct S *)menu, 0x1c);
        return;
    }

    if (func_10A3A8(0) == 0) {
        char *label = func_109980(0x1aaa);
        D_0015FFA4 = label;
        D_0015FFA8 = 30;
        func_10CBB0(menu, 6);
        return;
    }
    if (func_10A3C8() != 0) {
        char *label = func_109980(0x1aad);
        D_0015FFA4 = label;
        D_0015FFA8 = 30;
        func_10CBB0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_10CBB0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0015FFA4 = func_109980(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_10ADE0(slot) == 1)
                has_save = 1;
        }
        D_0015FFA8 = has_save ? 29 : 30;
        func_10CBB0(menu, 6);
        break;
    }
    default:
        func_10CBE0(menu);
        break;
    }
}
