/* RAC5 role
 * Symbol: func_0CA068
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
 * Evidence: func_131790 forwards to MEMCARD_GetSlotStatus. func_130310 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_00209C24. D_00209C28 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CA068; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CA068 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_00209B9C;
extern char *D_00209C24;
extern int D_00209C28;

extern int func_130C40(int unused);
extern unsigned char func_131790(unsigned int slot);
extern int func_130A58(int unused);
extern int func_130D38(void);
extern int func_130D58(void);
extern char *func_130310(int key);
extern void func_133548(struct S *menu, int state);
extern void func_133560(int *menu, int state);
extern void func_133590(int *menu);

void func_0CA068(int *menu)
{
    unsigned status;

    if (func_130C40(0) == 0) {
        func_133590(menu);
        return;
    }

    status = func_131790(D_00209B9C);
    if (func_130A58(1)) {
        func_133548((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_130D38)(0) == 0) {
        char *label = func_130310(0xa65);
        D_00209C24 = label;
        D_00209C28 = 30;
        func_133560(menu, 6);
        return;
    }
    if (func_130D58() != 0) {
        char *label = func_130310(0xa68);
        D_00209C24 = label;
        D_00209C28 = 30;
        func_133560(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_133560(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00209C24 = func_130310(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_131790(slot) == 1)
                has_save = 1;
        }
        D_00209C28 = has_save ? 29 : 30;
        func_133560(menu, 6);
        break;
    }
    default:
        func_133590(menu);
        break;
    }
}
