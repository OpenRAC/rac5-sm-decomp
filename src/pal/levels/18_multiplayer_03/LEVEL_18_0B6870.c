/* RAC5 role
 * Symbol: func_0B6870
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_10F330 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7568
 */
struct S;

extern unsigned int D_001B0094;
extern char *D_001B011C;
extern int D_001B0120;

extern int func_10E908(int unused);
extern unsigned char func_10F330(unsigned int slot);
extern int func_10E728(int unused);
extern int func_10E980(int unused);
extern int func_10E9A0(void);
extern char *func_10DFE0(int key);
extern void func_110A48(struct S *menu, int state);
extern void func_110A60(int *menu, int state);
extern void func_110A90(int *menu);

void func_0B6870(int *menu)
{
    unsigned status;

    if (func_10E908(0) == 0) {
        func_110A90(menu);
        return;
    }

    status = func_10F330(D_001B0094);
    if (func_10E728(1)) {
        func_110A48((struct S *)menu, 0x1c);
        return;
    }

    if (func_10E980(0) == 0) {
        char *label = func_10DFE0(0x1aaa);
        D_001B011C = label;
        D_001B0120 = 30;
        func_110A60(menu, 6);
        return;
    }
    if (func_10E9A0() != 0) {
        char *label = func_10DFE0(0x1aad);
        D_001B011C = label;
        D_001B0120 = 30;
        func_110A60(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_110A60(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001B011C = func_10DFE0(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_10F330(slot) == 1)
                has_save = 1;
        }
        D_001B0120 = has_save ? 29 : 30;
        func_110A60(menu, 6);
        break;
    }
    default:
        func_110A90(menu);
        break;
    }
}
