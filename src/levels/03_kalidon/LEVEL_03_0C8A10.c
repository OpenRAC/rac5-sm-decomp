/* RAC5 role
 * Symbol: func_0C8A10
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
 * Evidence: func_131CD8 forwards to MEMCARD_GetSlotStatus. func_130878 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_002192A4. D_002192A8 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C8A10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C8A10 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_0021921C;
extern char *D_002192A4;
extern int D_002192A8;

extern int func_1311A8(int unused);
extern unsigned char func_131CD8(unsigned int slot);
extern int func_130FC0(int unused);
extern int func_1312A0(void);
extern int func_1312C0(void);
extern char *func_130878(int key);
extern void func_133A90(struct S *menu, int state);
extern void func_133AA8(int *menu, int state);
extern void func_133AD8(int *menu);

void func_0C8A10(int *menu)
{
    unsigned status;

    if (func_1311A8(0) == 0) {
        func_133AD8(menu);
        return;
    }

    status = func_131CD8(D_0021921C);
    if (func_130FC0(1)) {
        func_133A90((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_1312A0)(0) == 0) {
        char *label = func_130878(0xa65);
        D_002192A4 = label;
        D_002192A8 = 30;
        func_133AA8(menu, 6);
        return;
    }
    if (func_1312C0() != 0) {
        char *label = func_130878(0xa68);
        D_002192A4 = label;
        D_002192A8 = 30;
        func_133AA8(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_133AA8(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_002192A4 = func_130878(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_131CD8(slot) == 1)
                has_save = 1;
        }
        D_002192A8 = has_save ? 29 : 30;
        func_133AA8(menu, 6);
        break;
    }
    default:
        func_133AD8(menu);
        break;
    }
}
