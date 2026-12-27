/* RAC5 role
 * Symbol: func_0CAC88
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_136910 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CBA10
 */
struct S;

extern unsigned int D_00214E9C;
extern char *D_00214F24;
extern int D_00214F28;

extern int func_135DE0(int unused);
extern unsigned char func_136910(unsigned int slot);
extern int func_135BF8(int unused);
extern int func_135ED8(int unused);
extern int func_135EF8(void);
extern char *func_1354B0(int key);
extern void func_1386C8(struct S *menu, int state);
extern void func_1386E0(int *menu, int state);
extern void func_138710(int *menu);

void func_0CAC88(int *menu)
{
    unsigned status;

    if (func_135DE0(0) == 0) {
        func_138710(menu);
        return;
    }

    status = func_136910(D_00214E9C);
    if (func_135BF8(1)) {
        func_1386C8((struct S *)menu, 0x1c);
        return;
    }

    if (func_135ED8(0) == 0) {
        char *label = func_1354B0(0x1aaa);
        D_00214F24 = label;
        D_00214F28 = 30;
        func_1386E0(menu, 6);
        return;
    }
    if (func_135EF8() != 0) {
        char *label = func_1354B0(0x1aad);
        D_00214F24 = label;
        D_00214F28 = 30;
        func_1386E0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_1386E0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00214F24 = func_1354B0(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_136910(slot) == 1)
                has_save = 1;
        }
        D_00214F28 = has_save ? 29 : 30;
        func_1386E0(menu, 6);
        break;
    }
    default:
        func_138710(menu);
        break;
    }
}
