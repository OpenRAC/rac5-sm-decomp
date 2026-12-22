/* RAC5 role
 * Symbol: func_0A1DC8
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
 * Evidence: func_0E3468 forwards to MEMCARD_GetSlotStatus. func_0E2118 looks
 *   up the texts 0xA65, 0xA68 and 0xA69, stored in D_0011137C. D_00111380 is
 *   30, or 29 when the slot has status 0 or 255 but one of the four slots has
 *   status 1. That status 1 means a used slot is inferred from this scan; the
 *   screens behind the state numbers are not identified.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A1DC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A1DC8 */
/* FRONTEND:0x018CA0, 368 bytes. Memory card menu prompt choice: picks a save-prompt label from the key slot and the four save slots, then shows the menu entry. */
struct S;

extern unsigned int D_001112F4;
extern char *D_0011137C;
extern int D_00111380;

extern int func_0E2A40(int unused);
extern unsigned char func_0E3468(unsigned int slot);
extern int func_0E2860(int unused);
extern int func_0E2AB8(void);
extern int func_0E2AD8(void);
extern char *func_0E2118(int key);
extern void func_0E4B80(struct S *menu, int state);
extern void func_0E4B98(int *menu, int state);
extern void func_0E4BC8(int *menu);

void func_0A1DC8(int *menu)
{
    unsigned status;

    if (func_0E2A40(0) == 0) {
        func_0E4BC8(menu);
        return;
    }

    status = func_0E3468(D_001112F4);
    if (func_0E2860(1)) {
        func_0E4B80((struct S *)menu, 0x1c);
        return;
    }

    if (((int (*)(int unused))func_0E2AB8)(0) == 0) {
        char *label = func_0E2118(0xa65);
        D_0011137C = label;
        D_00111380 = 30;
        func_0E4B98(menu, 6);
        return;
    }
    if (func_0E2AD8() != 0) {
        char *label = func_0E2118(0xa68);
        D_0011137C = label;
        D_00111380 = 30;
        func_0E4B98(menu, 6);
        return;
    }

    switch (status) {
    case 1:
        func_0E4B98(menu, 5);
        break;
    case 0:
    case 0xff: {
        unsigned int slot;
        int has_save = 0;

        D_0011137C = func_0E2118(0xa69);
        for (slot = 0; slot < 4; ++slot) {
            if (func_0E3468(slot) == 1)
                has_save = 1;
        }
        D_00111380 = has_save ? 29 : 30;
        func_0E4B98(menu, 6);
        break;
    }
    default:
        func_0E4BC8(menu);
        break;
    }
}
