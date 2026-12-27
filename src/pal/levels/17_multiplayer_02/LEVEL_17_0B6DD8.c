/* RAC5 role
 * Symbol: func_0B6DD8
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_10FBF8 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7AD0
 */
struct S;

extern unsigned int D_001A2214;
extern char *D_001A229C;
extern int D_001A22A0;

extern int func_10F1D0(int unused);
extern unsigned char func_10FBF8(unsigned int slot);
extern int func_10EFF0(int unused);
extern int func_10F248(int unused);
extern int func_10F268(void);
extern char *func_10E8A8(int key);
extern void func_111310(struct S *menu, int state);
extern void func_111328(int *menu, int state);
extern void func_111358(int *menu);

void func_0B6DD8(int *menu)
{
    unsigned status;

    if (func_10F1D0(0) == 0) {
        func_111358(menu);
        return;
    }

    status = func_10FBF8(D_001A2214);
    if (func_10EFF0(1)) {
        func_111310((struct S *)menu, 0x1c);
        return;
    }

    if (func_10F248(0) == 0) {
        char *label = func_10E8A8(0x1aaa);
        D_001A229C = label;
        D_001A22A0 = 30;
        func_111328(menu, 6);
        return;
    }
    if (func_10F268() != 0) {
        char *label = func_10E8A8(0x1aad);
        D_001A229C = label;
        D_001A22A0 = 30;
        func_111328(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_111328(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001A229C = func_10E8A8(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_10FBF8(slot) == 1)
                has_save = 1;
        }
        D_001A22A0 = has_save ? 29 : 30;
        func_111328(menu, 6);
        break;
    }
    default:
        func_111358(menu);
        break;
    }
}
