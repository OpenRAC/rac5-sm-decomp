/* RAC5 role
 * Symbol: func_0B7170
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_110D20 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7E68
 */
struct S;

extern unsigned int D_001AFD94;
extern char *D_001AFE1C;
extern int D_001AFE20;

extern int func_1102F8(int unused);
extern unsigned char func_110D20(unsigned int slot);
extern int func_110118(int unused);
extern int func_110370(int unused);
extern int func_110390(void);
extern char *func_10F9D0(int key);
extern void func_112438(struct S *menu, int state);
extern void func_112450(int *menu, int state);
extern void func_112480(int *menu);

void func_0B7170(int *menu)
{
    unsigned status;

    if (func_1102F8(0) == 0) {
        func_112480(menu);
        return;
    }

    status = func_110D20(D_001AFD94);
    if (func_110118(1)) {
        func_112438((struct S *)menu, 0x1c);
        return;
    }

    if (func_110370(0) == 0) {
        char *label = func_10F9D0(0x1aaa);
        D_001AFE1C = label;
        D_001AFE20 = 30;
        func_112450(menu, 6);
        return;
    }
    if (func_110390() != 0) {
        char *label = func_10F9D0(0x1aad);
        D_001AFE1C = label;
        D_001AFE20 = 30;
        func_112450(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_112450(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001AFE1C = func_10F9D0(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_110D20(slot) == 1)
                has_save = 1;
        }
        D_001AFE20 = has_save ? 29 : 30;
        func_112450(menu, 6);
        break;
    }
    default:
        func_112480(menu);
        break;
    }
}
