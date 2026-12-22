/* RAC5 role
 * Symbol: func_0CF538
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
 * Evidence: func_139CC0 forwards to MEMCARD_GetSlotStatus. func_138860 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_00215BE4. D_00215BE8 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CF538; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CF538 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_00215B5C;
extern char *D_00215BE4;
extern int D_00215BE8;

extern int func_139190(int unused);
extern unsigned char func_139CC0(unsigned int slot);
extern int func_138FA8(int unused);
extern int func_139288(void);
extern int func_1392A8(void);
extern char *func_138860(int key);
extern void func_13BA78(struct S *menu, int state);
extern void func_13BA90(int *menu, int state);
extern void func_13BAC0(int *menu);

void func_0CF538(int *menu)
{
    unsigned status;

    if (func_139190(0) == 0) {
        func_13BAC0(menu);
        return;
    }

    status = func_139CC0(D_00215B5C);
    if (func_138FA8(1)) {
        func_13BA78((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_139288)(0) == 0) {
        char *label = func_138860(0xa65);
        D_00215BE4 = label;
        D_00215BE8 = 30;
        func_13BA90(menu, 6);
        return;
    }
    if (func_1392A8() != 0) {
        char *label = func_138860(0xa68);
        D_00215BE4 = label;
        D_00215BE8 = 30;
        func_13BA90(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_13BA90(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_00215BE4 = func_138860(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_139CC0(slot) == 1)
                has_save = 1;
        }
        D_00215BE8 = has_save ? 29 : 30;
        func_13BA90(menu, 6);
        break;
    }
    default:
        func_13BAC0(menu);
        break;
    }
}
