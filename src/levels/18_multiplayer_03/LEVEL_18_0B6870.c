/* RAC5 role
 * Symbol: func_0B6870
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
 * Evidence: func_10F330 forwards to MEMCARD_GetSlotStatus. func_10DFE0 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_001B011C. D_001B0120 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B6870; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B6870 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_001B0094;
extern char *D_001B011C;
extern int D_001B0120;

extern int func_10E908(int unused);
extern unsigned char func_10F330(unsigned int slot);
extern int func_10E728(int unused);
extern int func_10E980(void);
extern int func_10E9A0(void);
extern char *func_10DFE0(int key);
extern void func_110A48(struct S *menu, int state);
extern void func_110A60(int *menu, int state);
extern void func_110A90(int *menu);

void func_0B6870(int *menu)
{
    unsigned status;

    if (func_10E908(0) == 0) {
        func_110A90(menu);
        return;
    }

    status = func_10F330(D_001B0094);
    if (func_10E728(1)) {
        func_110A48((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_10E980)(0) == 0) {
        char *label = func_10DFE0(0xa65);
        D_001B011C = label;
        D_001B0120 = 30;
        func_110A60(menu, 6);
        return;
    }
    if (func_10E9A0() != 0) {
        char *label = func_10DFE0(0xa68);
        D_001B011C = label;
        D_001B0120 = 30;
        func_110A60(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_110A60(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001B011C = func_10DFE0(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_10F330(slot) == 1)
                has_save = 1;
        }
        D_001B0120 = has_save ? 29 : 30;
        func_110A60(menu, 6);
        break;
    }
    default:
        func_110A90(menu);
        break;
    }
}
