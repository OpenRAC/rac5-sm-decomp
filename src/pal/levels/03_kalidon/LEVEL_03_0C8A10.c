/* RAC5 role
 * Symbol: func_0C8A10
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_131CD8 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9798
 */
struct S;

extern unsigned int D_0021921C;
extern char *D_002192A4;
extern int D_002192A8;

extern int func_1311A8(int unused);
extern unsigned char func_131CD8(unsigned int slot);
extern int func_130FC0(int unused);
extern int func_1312A0(int unused);
extern int func_1312C0(void);
extern char *func_130878(int key);
extern void func_133A90(struct S *menu, int state);
extern void func_133AA8(int *menu, int state);
extern void func_133AD8(int *menu);

void func_0C8A10(int *menu)
{
    unsigned status;

    if (func_1311A8(0) == 0) {
        func_133AD8(menu);
        return;
    }

    status = func_131CD8(D_0021921C);
    if (func_130FC0(1)) {
        func_133A90((struct S *)menu, 0x1c);
        return;
    }

    if (func_1312A0(0) == 0) {
        char *label = func_130878(0x1aaa);
        D_002192A4 = label;
        D_002192A8 = 30;
        func_133AA8(menu, 6);
        return;
    }
    if (func_1312C0() != 0) {
        char *label = func_130878(0x1aad);
        D_002192A4 = label;
        D_002192A8 = 30;
        func_133AA8(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_133AA8(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_002192A4 = func_130878(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_131CD8(slot) == 1)
                has_save = 1;
        }
        D_002192A8 = has_save ? 29 : 30;
        func_133AA8(menu, 6);
        break;
    }
    default:
        func_133AD8(menu);
        break;
    }
}
