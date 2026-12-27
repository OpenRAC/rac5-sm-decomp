/* RAC5 role
 * Symbol: func_0CF538
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_139CC0 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D02C0
 */
struct S;

extern unsigned int D_00215B5C;
extern char *D_00215BE4;
extern int D_00215BE8;

extern int func_139190(int unused);
extern unsigned char func_139CC0(unsigned int slot);
extern int func_138FA8(int unused);
extern int func_139288(int unused);
extern int func_1392A8(void);
extern char *func_138860(int key);
extern void func_13BA78(struct S *menu, int state);
extern void func_13BA90(int *menu, int state);
extern void func_13BAC0(int *menu);

void func_0CF538(int *menu)
{
    unsigned status;

    if (func_139190(0) == 0) {
        func_13BAC0(menu);
        return;
    }

    status = func_139CC0(D_00215B5C);
    if (func_138FA8(1)) {
        func_13BA78((struct S *)menu, 0x1c);
        return;
    }

    if (func_139288(0) == 0) {
        char *label = func_138860(0x1aaa);
        D_00215BE4 = label;
        D_00215BE8 = 30;
        func_13BA90(menu, 6);
        return;
    }
    if (func_1392A8() != 0) {
        char *label = func_138860(0x1aad);
        D_00215BE4 = label;
        D_00215BE8 = 30;
        func_13BA90(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_13BA90(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00215BE4 = func_138860(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_139CC0(slot) == 1)
                has_save = 1;
        }
        D_00215BE8 = has_save ? 29 : 30;
        func_13BA90(menu, 6);
        break;
    }
    default:
        func_13BAC0(menu);
        break;
    }
}
