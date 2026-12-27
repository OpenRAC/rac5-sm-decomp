/* RAC5 role
 * Symbol: func_0C3528
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_129FE0 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C42A0
 */
struct S;

extern unsigned int D_001EFA9C;
extern char *D_001EFB24;
extern int D_001EFB28;

extern int func_1294B0(int unused);
extern unsigned char func_129FE0(unsigned int slot);
extern int func_1292C8(int unused);
extern int func_1295A8(int unused);
extern int func_1295C8(void);
extern char *func_128B80(int key);
extern void func_12BD98(struct S *menu, int state);
extern void func_12BDB0(int *menu, int state);
extern void func_12BDE0(int *menu);

void func_0C3528(int *menu)
{
    unsigned status;

    if (func_1294B0(0) == 0) {
        func_12BDE0(menu);
        return;
    }

    status = func_129FE0(D_001EFA9C);
    if (func_1292C8(1)) {
        func_12BD98((struct S *)menu, 0x1c);
        return;
    }

    if (func_1295A8(0) == 0) {
        char *label = func_128B80(0x1aaa);
        D_001EFB24 = label;
        D_001EFB28 = 30;
        func_12BDB0(menu, 6);
        return;
    }
    if (func_1295C8() != 0) {
        char *label = func_128B80(0x1aad);
        D_001EFB24 = label;
        D_001EFB28 = 30;
        func_12BDB0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_12BDB0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001EFB24 = func_128B80(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_129FE0(slot) == 1)
                has_save = 1;
        }
        D_001EFB28 = has_save ? 29 : 30;
        func_12BDB0(menu, 6);
        break;
    }
    default:
        func_12BDE0(menu);
        break;
    }
}
