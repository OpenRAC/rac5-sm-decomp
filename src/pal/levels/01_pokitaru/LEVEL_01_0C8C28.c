/* RAC5 role
 * Symbol: func_0C8C28
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_133910 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C99B0
 */
struct S;

extern unsigned int D_00200B9C;
extern char *D_00200C24;
extern int D_00200C28;

extern int func_132DE0(int unused);
extern unsigned char func_133910(unsigned int slot);
extern int func_132BF8(int unused);
extern int func_132ED8(int unused);
extern int func_132EF8(void);
extern char *func_1324B0(int key);
extern void func_1356C8(struct S *menu, int state);
extern void func_1356E0(int *menu, int state);
extern void func_135710(int *menu);

void func_0C8C28(int *menu)
{
    unsigned status;

    if (func_132DE0(0) == 0) {
        func_135710(menu);
        return;
    }

    status = func_133910(D_00200B9C);
    if (func_132BF8(1)) {
        func_1356C8((struct S *)menu, 0x1c);
        return;
    }

    if (func_132ED8(0) == 0) {
        char *label = func_1324B0(0x1aaa);
        D_00200C24 = label;
        D_00200C28 = 30;
        func_1356E0(menu, 6);
        return;
    }
    if (func_132EF8() != 0) {
        char *label = func_1324B0(0x1aad);
        D_00200C24 = label;
        D_00200C28 = 30;
        func_1356E0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_1356E0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00200C24 = func_1324B0(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_133910(slot) == 1)
                has_save = 1;
        }
        D_00200C28 = has_save ? 29 : 30;
        func_1356E0(menu, 6);
        break;
    }
    default:
        func_135710(menu);
        break;
    }
}
