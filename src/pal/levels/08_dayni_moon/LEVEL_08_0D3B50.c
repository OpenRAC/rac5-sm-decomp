/* RAC5 role
 * Symbol: func_0D3B50
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_144E48 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D48D8
 */
struct S;

extern unsigned int D_00249A5C;
extern char *D_00249AE4;
extern int D_00249AE8;

extern int func_144318(int unused);
extern unsigned char func_144E48(unsigned int slot);
extern int func_144130(int unused);
extern int func_144410(int unused);
extern int func_144430(void);
extern char *func_1439E8(int key);
extern void func_146C00(struct S *menu, int state);
extern void func_146C18(int *menu, int state);
extern void func_146C48(int *menu);

void func_0D3B50(int *menu)
{
    unsigned status;

    if (func_144318(0) == 0) {
        func_146C48(menu);
        return;
    }

    status = func_144E48(D_00249A5C);
    if (func_144130(1)) {
        func_146C00((struct S *)menu, 0x1c);
        return;
    }

    if (func_144410(0) == 0) {
        char *label = func_1439E8(0x1aaa);
        D_00249AE4 = label;
        D_00249AE8 = 30;
        func_146C18(menu, 6);
        return;
    }
    if (func_144430() != 0) {
        char *label = func_1439E8(0x1aad);
        D_00249AE4 = label;
        D_00249AE8 = 30;
        func_146C18(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_146C18(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00249AE4 = func_1439E8(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_144E48(slot) == 1)
                has_save = 1;
        }
        D_00249AE8 = has_save ? 29 : 30;
        func_146C18(menu, 6);
        break;
    }
    default:
        func_146C48(menu);
        break;
    }
}
