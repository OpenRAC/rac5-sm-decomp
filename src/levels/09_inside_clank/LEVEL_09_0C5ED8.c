/* RAC5 role
 * Symbol: func_0C5ED8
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
 * Evidence: func_12C8A8 forwards to MEMCARD_GetSlotStatus. func_12B448 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_001EAA24. D_001EAA28 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C5ED8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C5ED8 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_001EA99C;
extern char *D_001EAA24;
extern int D_001EAA28;

extern int func_12BD78(int unused);
extern unsigned char func_12C8A8(unsigned int slot);
extern int func_12BB90(int unused);
extern int func_12BE70(void);
extern int func_12BE90(void);
extern char *func_12B448(int key);
extern void func_12E660(struct S *menu, int state);
extern void func_12E678(int *menu, int state);
extern void func_12E6A8(int *menu);

void func_0C5ED8(int *menu)
{
    unsigned status;

    if (func_12BD78(0) == 0) {
        func_12E6A8(menu);
        return;
    }

    status = func_12C8A8(D_001EA99C);
    if (func_12BB90(1)) {
        func_12E660((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_12BE70)(0) == 0) {
        char *label = func_12B448(0xa65);
        D_001EAA24 = label;
        D_001EAA28 = 30;
        func_12E678(menu, 6);
        return;
    }
    if (func_12BE90() != 0) {
        char *label = func_12B448(0xa68);
        D_001EAA24 = label;
        D_001EAA28 = 30;
        func_12E678(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_12E678(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001EAA24 = func_12B448(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_12C8A8(slot) == 1)
                has_save = 1;
        }
        D_001EAA28 = has_save ? 29 : 30;
        func_12E678(menu, 6);
        break;
    }
    default:
        func_12E6A8(menu);
        break;
    }
}
