/* RAC5 role
 * Symbol: func_0BF9C8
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
 * Evidence: func_125088 forwards to MEMCARD_GetSlotStatus. func_123C28 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_001D4024. D_001D4028 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BF9C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BF9C8 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_001D3F9C;
extern char *D_001D4024;
extern int D_001D4028;

extern int func_124558(int unused);
extern unsigned char func_125088(unsigned int slot);
extern int func_124370(int unused);
extern int func_124650(void);
extern int func_124670(void);
extern char *func_123C28(int key);
extern void func_126E40(struct S *menu, int state);
extern void func_126E58(int *menu, int state);
extern void func_126E88(int *menu);

void func_0BF9C8(int *menu)
{
    unsigned status;

    if (func_124558(0) == 0) {
        func_126E88(menu);
        return;
    }

    status = func_125088(D_001D3F9C);
    if (func_124370(1)) {
        func_126E40((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_124650)(0) == 0) {
        char *label = func_123C28(0xa65);
        D_001D4024 = label;
        D_001D4028 = 30;
        func_126E58(menu, 6);
        return;
    }
    if (func_124670() != 0) {
        char *label = func_123C28(0xa68);
        D_001D4024 = label;
        D_001D4028 = 30;
        func_126E58(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_126E58(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001D4024 = func_123C28(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_125088(slot) == 1)
                has_save = 1;
        }
        D_001D4028 = has_save ? 29 : 30;
        func_126E58(menu, 6);
        break;
    }
    default:
        func_126E88(menu);
        break;
    }
}
