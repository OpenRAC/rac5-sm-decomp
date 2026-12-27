/* RAC5 role
 * Symbol: func_0BF9C8
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_125088 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C06E0
 */
struct S;

extern unsigned int D_001D3F9C;
extern char *D_001D4024;
extern int D_001D4028;

extern int func_124558(int unused);
extern unsigned char func_125088(unsigned int slot);
extern int func_124370(int unused);
extern int func_124650(int unused);
extern int func_124670(void);
extern char *func_123C28(int key);
extern void func_126E40(struct S *menu, int state);
extern void func_126E58(int *menu, int state);
extern void func_126E88(int *menu);

void func_0BF9C8(int *menu)
{
    unsigned status;

    if (func_124558(0) == 0) {
        func_126E88(menu);
        return;
    }

    status = func_125088(D_001D3F9C);
    if (func_124370(1)) {
        func_126E40((struct S *)menu, 0x1c);
        return;
    }

    if (func_124650(0) == 0) {
        char *label = func_123C28(0x1aaa);
        D_001D4024 = label;
        D_001D4028 = 30;
        func_126E58(menu, 6);
        return;
    }
    if (func_124670() != 0) {
        char *label = func_123C28(0x1aad);
        D_001D4024 = label;
        D_001D4028 = 30;
        func_126E58(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_126E58(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001D4024 = func_123C28(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_125088(slot) == 1)
                has_save = 1;
        }
        D_001D4028 = has_save ? 29 : 30;
        func_126E58(menu, 6);
        break;
    }
    default:
        func_126E88(menu);
        break;
    }
}
