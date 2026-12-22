/* RAC5 role
 * Symbol: func_0B7898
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
 * Evidence: func_110680 forwards to MEMCARD_GetSlotStatus. func_10F330 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_001AEC9C. D_001AECA0 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B7898; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B7898 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_001AEC14;
extern char *D_001AEC9C;
extern int D_001AECA0;

extern int func_10FC58(int unused);
extern unsigned char func_110680(unsigned int slot);
extern int func_10FA78(int unused);
extern int func_10FCD0(void);
extern int func_10FCF0(void);
extern char *func_10F330(int key);
extern void func_111D98(struct S *menu, int state);
extern void func_111DB0(int *menu, int state);
extern void func_111DE0(int *menu);

void func_0B7898(int *menu)
{
    unsigned status;

    if (func_10FC58(0) == 0) {
        func_111DE0(menu);
        return;
    }

    status = func_110680(D_001AEC14);
    if (func_10FA78(1)) {
        func_111D98((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_10FCD0)(0) == 0) {
        char *label = func_10F330(0xa65);
        D_001AEC9C = label;
        D_001AECA0 = 30;
        func_111DB0(menu, 6);
        return;
    }
    if (func_10FCF0() != 0) {
        char *label = func_10F330(0xa68);
        D_001AEC9C = label;
        D_001AECA0 = 30;
        func_111DB0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_111DB0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_001AEC9C = func_10F330(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_110680(slot) == 1)
                has_save = 1;
        }
        D_001AECA0 = has_save ? 29 : 30;
        func_111DB0(menu, 6);
        break;
    }
    default:
        func_111DE0(menu);
        break;
    }
}
