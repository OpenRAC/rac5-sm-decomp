/* RAC5 role
 * Symbol: func_0B7898
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_110680 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8590
 */
struct S;

extern unsigned int D_001AEC14;
extern char *D_001AEC9C;
extern int D_001AECA0;

extern int func_10FC58(int unused);
extern unsigned char func_110680(unsigned int slot);
extern int func_10FA78(int unused);
extern int func_10FCD0(int unused);
extern int func_10FCF0(void);
extern char *func_10F330(int key);
extern void func_111D98(struct S *menu, int state);
extern void func_111DB0(int *menu, int state);
extern void func_111DE0(int *menu);

void func_0B7898(int *menu)
{
    unsigned status;

    if (func_10FC58(0) == 0) {
        func_111DE0(menu);
        return;
    }

    status = func_110680(D_001AEC14);
    if (func_10FA78(1)) {
        func_111D98((struct S *)menu, 0x1c);
        return;
    }

    if (func_10FCD0(0) == 0) {
        char *label = func_10F330(0x1aaa);
        D_001AEC9C = label;
        D_001AECA0 = 30;
        func_111DB0(menu, 6);
        return;
    }
    if (func_10FCF0() != 0) {
        char *label = func_10F330(0x1aad);
        D_001AEC9C = label;
        D_001AECA0 = 30;
        func_111DB0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_111DB0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001AEC9C = func_10F330(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_110680(slot) == 1)
                has_save = 1;
        }
        D_001AECA0 = has_save ? 29 : 30;
        func_111DB0(menu, 6);
        break;
    }
    default:
        func_111DE0(menu);
        break;
    }
}
