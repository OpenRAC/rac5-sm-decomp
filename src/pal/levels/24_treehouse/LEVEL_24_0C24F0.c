/* RAC5 role
 * Symbol: func_0C24F0
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_129410 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C3218
 */
struct S;

extern unsigned int D_001D181C;
extern char *D_001D18A4;
extern int D_001D18A8;

extern int func_1288E0(int unused);
extern unsigned char func_129410(unsigned int slot);
extern int func_1286F8(int unused);
extern int func_1289D8(int unused);
extern int func_1289F8(void);
extern char *func_127FB0(int key);
extern void func_12B1C8(struct S *menu, int state);
extern void func_12B1E0(int *menu, int state);
extern void func_12B210(int *menu);

void func_0C24F0(int *menu)
{
    unsigned status;

    if (func_1288E0(0) == 0) {
        func_12B210(menu);
        return;
    }

    status = func_129410(D_001D181C);
    if (func_1286F8(1)) {
        func_12B1C8((struct S *)menu, 0x1c);
        return;
    }

    if (func_1289D8(0) == 0) {
        char *label = func_127FB0(0x1aaa);
        D_001D18A4 = label;
        D_001D18A8 = 30;
        func_12B1E0(menu, 6);
        return;
    }
    if (func_1289F8() != 0) {
        char *label = func_127FB0(0x1aad);
        D_001D18A4 = label;
        D_001D18A8 = 30;
        func_12B1E0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_12B1E0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001D18A4 = func_127FB0(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_129410(slot) == 1)
                has_save = 1;
        }
        D_001D18A8 = has_save ? 29 : 30;
        func_12B1E0(menu, 6);
        break;
    }
    default:
        func_12B210(menu);
        break;
    }
}
