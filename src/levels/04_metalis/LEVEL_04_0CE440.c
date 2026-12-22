/* RAC5 role
 * Symbol: func_0CE440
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
 * Evidence: func_13FD90 forwards to MEMCARD_GetSlotStatus. func_13E930 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_0021A0E4. D_0021A0E8 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CE440; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CE440 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_0021A05C;
extern char *D_0021A0E4;
extern int D_0021A0E8;

extern int func_13F260(int unused);
extern unsigned char func_13FD90(unsigned int slot);
extern int func_13F078(int unused);
extern int func_13F358(void);
extern int func_13F378(void);
extern char *func_13E930(int key);
extern void func_141B48(struct S *menu, int state);
extern void func_141B60(int *menu, int state);
extern void func_141B90(int *menu);

void func_0CE440(int *menu)
{
    unsigned status;

    if (func_13F260(0) == 0) {
        func_141B90(menu);
        return;
    }

    status = func_13FD90(D_0021A05C);
    if (func_13F078(1)) {
        func_141B48((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_13F358)(0) == 0) {
        char *label = func_13E930(0xa65);
        D_0021A0E4 = label;
        D_0021A0E8 = 30;
        func_141B60(menu, 6);
        return;
    }
    if (func_13F378() != 0) {
        char *label = func_13E930(0xa68);
        D_0021A0E4 = label;
        D_0021A0E8 = 30;
        func_141B60(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_141B60(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0021A0E4 = func_13E930(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_13FD90(slot) == 1)
                has_save = 1;
        }
        D_0021A0E8 = has_save ? 29 : 30;
        func_141B60(menu, 6);
        break;
    }
    default:
        func_141B90(menu);
        break;
    }
}
