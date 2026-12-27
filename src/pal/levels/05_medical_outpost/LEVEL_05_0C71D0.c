/* RAC5 role
 * Symbol: func_0C71D0
 * Name: ValidateLoadSlot
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reject missing or corrupt save data and advance to state 5 for a valid slot.
 *   For an empty selection check whether another slot can be loaded.
 * Evidence: func_12F288 tests four slots for status 1. Messages 0x1AAA, 0x1AAD and 0x1AAE
 *   distinguish absent data, corruption and an empty slot.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7F48
 */
struct S;

extern unsigned int D_001EFF1C;
extern char *D_001EFFA4;
extern int D_001EFFA8;

extern int func_12E758(int unused);
extern unsigned char func_12F288(unsigned int slot);
extern int func_12E570(int unused);
extern int func_12E850(int unused);
extern int func_12E870(void);
extern char *func_12DE28(int key);
extern void func_131040(struct S *menu, int state);
extern void func_131058(int *menu, int state);
extern void func_131088(int *menu);

void func_0C71D0(int *menu)
{
    unsigned status;

    if (func_12E758(0) == 0) {
        func_131088(menu);
        return;
    }

    status = func_12F288(D_001EFF1C);
    if (func_12E570(1)) {
        func_131040((struct S *)menu, 0x1c);
        return;
    }

    if (func_12E850(0) == 0) {
        char *label = func_12DE28(0x1aaa);
        D_001EFFA4 = label;
        D_001EFFA8 = 30;
        func_131058(menu, 6);
        return;
    }
    if (func_12E870() != 0) {
        char *label = func_12DE28(0x1aad);
        D_001EFFA4 = label;
        D_001EFFA8 = 30;
        func_131058(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_131058(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001EFFA4 = func_12DE28(0x1aae);
        for (slot = 0; slot < 4; ++slot) {
            if (func_12F288(slot) == 1)
                has_save = 1;
        }
        D_001EFFA8 = has_save ? 29 : 30;
        func_131058(menu, 6);
        break;
    }
    default:
        func_131088(menu);
        break;
    }
}
