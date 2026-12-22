/* RAC5 role
 * Symbol: func_0B70D8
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
 * Evidence: func_10ADE0 forwards to MEMCARD_GetSlotStatus. func_109980 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_0015FFA4. D_0015FFA8 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B70D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B70D8 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_0015FF1C;
extern char *D_0015FFA4;
extern int D_0015FFA8;

extern int func_10A2B0(int unused);
extern unsigned char func_10ADE0(unsigned int slot);
extern int func_10A0C8(int unused);
extern int func_10A3A8(void);
extern int func_10A3C8(void);
extern char *func_109980(int key);
extern void func_10CB98(struct S *menu, int state);
extern void func_10CBB0(int *menu, int state);
extern void func_10CBE0(int *menu);

void func_0B70D8(int *menu)
{
    unsigned status;

    if (func_10A2B0(0) == 0) {
        func_10CBE0(menu);
        return;
    }

    status = func_10ADE0(D_0015FF1C);
    if (func_10A0C8(1)) {
        func_10CB98((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_10A3A8)(0) == 0) {
        char *label = func_109980(0xa65);
        D_0015FFA4 = label;
        D_0015FFA8 = 30;
        func_10CBB0(menu, 6);
        return;
    }
    if (func_10A3C8() != 0) {
        char *label = func_109980(0xa68);
        D_0015FFA4 = label;
        D_0015FFA8 = 30;
        func_10CBB0(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_10CBB0(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0015FFA4 = func_109980(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_10ADE0(slot) == 1)
                has_save = 1;
        }
        D_0015FFA8 = has_save ? 29 : 30;
        func_10CBB0(menu, 6);
        break;
    }
    default:
        func_10CBE0(menu);
        break;
    }
}
