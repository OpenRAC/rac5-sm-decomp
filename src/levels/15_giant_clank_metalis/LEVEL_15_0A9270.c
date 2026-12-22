/* RAC5 role
 * Symbol: func_0A9270
 * Name: SelectCardSlotPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Chooses the next state of the memory card menu for the selected
 *   slot, together with a message. Requests target -1 when the first check
 *   fails and state 28 while the card is unavailable. Two card checks and slot
 *   status 0 or 255 lead to state 6 with a message text and a follow-up value.
 *   Slot status 1 leads to state 5 without a message, and any other status to
 *   target -1.
 * Evidence: func_0F27D8 forwards to MEMCARD_GetSlotStatus. func_0F1378 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_001558A4. D_001558A8 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A9270; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0A9270 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_0015581C;
extern char *D_001558A4;
extern int D_001558A8;

extern int func_0F1CA8(int unused);
extern unsigned char func_0F27D8(unsigned int slot);
extern int func_0F1AC0(int unused);
extern int func_0F1DA0(void);
extern int func_0F1DC0(void);
extern char *func_0F1378(int key);
extern void func_0F4590(struct S *menu, int state);
extern void func_0F45A8(int *menu, int state);
extern void func_0F45D8(int *menu);

void func_0A9270(int *menu)
{
    unsigned status;

    if (func_0F1CA8(0) == 0) {
        func_0F45D8(menu);
        return;
    }

    status = func_0F27D8(D_0015581C);
    if (func_0F1AC0(1)) {
        func_0F4590((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_0F1DA0)(0) == 0) {
        char *label = func_0F1378(0xa65);
        D_001558A4 = label;
        D_001558A8 = 30;
        func_0F45A8(menu, 6);
        return;
    }
    if (func_0F1DC0() != 0) {
        char *label = func_0F1378(0xa68);
        D_001558A4 = label;
        D_001558A8 = 30;
        func_0F45A8(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0F45A8(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001558A4 = func_0F1378(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0F27D8(slot) == 1)
                has_save = 1;
        }
        D_001558A8 = has_save ? 29 : 30;
        func_0F45A8(menu, 6);
        break;
    }
    default:
        func_0F45D8(menu);
        break;
    }
}
