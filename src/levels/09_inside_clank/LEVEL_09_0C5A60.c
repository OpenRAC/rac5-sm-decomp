/* RAC5 role
 * Symbol: func_0C5A60
 * Name: SelectCardMenuState
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Chooses the next state of the memory card menu from the card
 *   checks and the status of the selected slot. Requests target -1 when the
 *   first check fails, state 28 while the card is unavailable, and state 9,
 *   23, 14, 11 or 7 for the other failed checks. When all checks pass, slot
 *   status 1 leads to state 2, status 0 or 255 to state 3, and any other
 *   status to target -1.
 * Evidence: func_12C8A8 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001EA99C, and func_12BB90 reports a busy or unready card. func_12BD78,
 *   func_12BE70, func_12BE90 and func_12BD98 test single bits of one status
 *   word; func_12C6C8 compares two words of the card control block. D_001EA9B0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C5A60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C5A60 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001EA99C;
extern unsigned char D_001EA9B0;

extern int func_12BD78(int unused);
extern unsigned char func_12C8A8(unsigned int slot);
extern int func_12BB90(int unused);
extern int func_12BE70(void);
extern int func_12C6C8(void);
extern int func_12BE90(void);
extern int func_12BD98(void);
extern void func_12E660(struct S *menu, int state);
extern void func_12E678(int *menu, int state);
extern void func_12E6A8(int *menu);

void func_0C5A60(int *menu)
{
    unsigned status;

    if (func_12BD78(0) == 0) {
        func_12E6A8(menu);
        return;
    }

    status = func_12C8A8(D_001EA99C);
    if (func_12BB90(1)) {
        func_12E660((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_12BE70)(0) == 0) {
        func_12E678(menu, 9);
    } else if (func_12C6C8() == 0) {
        if (D_001EA9B0)
            func_12E678(menu, 0x17);
        else
            func_12E678(menu, 0x0e);
    } else if (func_12BE90()) {
        func_12E678(menu, 0x0b);
    } else if (((int (*)(int unused))func_12BD98)(0) == 0) {
        func_12E678(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_12E678(menu, 2);
            break;
        case 0:
        case 0xff:
            func_12E678(menu, 3);
            break;
        default:
            func_12E6A8(menu);
            break;
        }
    }
}
