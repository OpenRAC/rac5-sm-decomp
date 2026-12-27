/* RAC5 role
 * Symbol: func_0C5ED8
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_12C8A8 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6C60
 */
struct S;

extern unsigned int D_001EA99C;
extern char *D_001EAA24;
extern int D_001EAA28;

extern int func_12BD78(int unused);
extern unsigned char func_12C8A8(unsigned int slot);
extern int func_12BB90(int unused);
extern int func_12BE70(int unused);
extern int func_12BE90(void);
extern char *func_12B448(int key);
extern void func_12E660(struct S *menu, int state);
extern void func_12E678(int *menu, int state);
extern void func_12E6A8(int *menu);

void func_0C5ED8(int *menu)
{
    unsigned status;

    if (func_12BD78(0) == 0) {
        func_12E6A8(menu);
        return;
    }

    status = func_12C8A8(D_001EA99C);
    if (func_12BB90(1)) {
        func_12E660((struct S *)menu, 0x1c);
        return;
    }

    if (func_12BE70(0) == 0) {
        char *label = func_12B448(0x1aaa);
        D_001EAA24 = label;
        D_001EAA28 = 30;
        func_12E678(menu, 6);
        return;
    }
    if (func_12BE90() != 0) {
        char *label = func_12B448(0x1aad);
        D_001EAA24 = label;
        D_001EAA28 = 30;
        func_12E678(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_12E678(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001EAA24 = func_12B448(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_12C8A8(slot) == 1)
                has_save = 1;
        }
        D_001EAA28 = has_save ? 29 : 30;
        func_12E678(menu, 6);
        break;
    }
    default:
        func_12E6A8(menu);
        break;
    }
}
