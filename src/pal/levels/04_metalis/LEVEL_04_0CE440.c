/* RAC5 role
 * Symbol: func_0CE440
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_13FD90 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF1C8
 */
struct S;

extern unsigned int D_0021A05C;
extern char *D_0021A0E4;
extern int D_0021A0E8;

extern int func_13F260(int unused);
extern unsigned char func_13FD90(unsigned int slot);
extern int func_13F078(int unused);
extern int func_13F358(int unused);
extern int func_13F378(void);
extern char *func_13E930(int key);
extern void func_141B48(struct S *menu, int state);
extern void func_141B60(int *menu, int state);
extern void func_141B90(int *menu);

void func_0CE440(int *menu)
{
    unsigned status;

    if (func_13F260(0) == 0) {
        func_141B90(menu);
        return;
    }

    status = func_13FD90(D_0021A05C);
    if (func_13F078(1)) {
        func_141B48((struct S *)menu, 0x1c);
        return;
    }

    if (func_13F358(0) == 0) {
        char *label = func_13E930(0x1aaa);
        D_0021A0E4 = label;
        D_0021A0E8 = 30;
        func_141B60(menu, 6);
        return;
    }
    if (func_13F378() != 0) {
        char *label = func_13E930(0x1aad);
        D_0021A0E4 = label;
        D_0021A0E8 = 30;
        func_141B60(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_141B60(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0021A0E4 = func_13E930(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_13FD90(slot) == 1)
                has_save = 1;
        }
        D_0021A0E8 = has_save ? 29 : 30;
        func_141B60(menu, 6);
        break;
    }
    default:
        func_141B90(menu);
        break;
    }
}
