/* RAC5 role
 * Symbol: func_0A1DC8
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_0E3468 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2A50
 */
struct S;

extern unsigned int D_001112F4;
extern char *D_0011137C;
extern int D_00111380;

extern int func_0E2A40(int unused);
extern unsigned char func_0E3468(unsigned int slot);
extern int func_0E2860(int unused);
extern int func_0E2AB8(int unused);
extern int func_0E2AD8(void);
extern char *func_0E2118(int key);
extern void func_0E4B80(struct S *menu, int state);
extern void func_0E4B98(int *menu, int state);
extern void func_0E4BC8(int *menu);

void func_0A1DC8(int *menu)
{
    unsigned status;

    if (func_0E2A40(0) == 0) {
        func_0E4BC8(menu);
        return;
    }

    status = func_0E3468(D_001112F4);
    if (func_0E2860(1)) {
        func_0E4B80((struct S *)menu, 0x1c);
        return;
    }

    if (func_0E2AB8(0) == 0) {
        char *label = func_0E2118(0x1aaa);
        D_0011137C = label;
        D_00111380 = 30;
        func_0E4B98(menu, 6);
        return;
    }
    if (func_0E2AD8() != 0) {
        char *label = func_0E2118(0x1aad);
        D_0011137C = label;
        D_00111380 = 30;
        func_0E4B98(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0E4B98(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0011137C = func_0E2118(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0E3468(slot) == 1)
                has_save = 1;
        }
        D_00111380 = has_save ? 29 : 30;
        func_0E4B98(menu, 6);
        break;
    }
    default:
        func_0E4BC8(menu);
        break;
    }
}
