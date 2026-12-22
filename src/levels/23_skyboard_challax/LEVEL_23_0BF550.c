/* RAC5 role
 * Symbol: func_0BF550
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
 * Evidence: func_125088 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001D3F9C, and func_124370 reports a busy or unready card. func_124558,
 *   func_124650, func_124670 and func_124578 test single bits of one status
 *   word; func_124EA8 compares two words of the card control block. D_001D3FB0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BF550; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BF550 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001D3F9C;
extern unsigned char D_001D3FB0;

extern int func_124558(int unused);
extern unsigned char func_125088(unsigned int slot);
extern int func_124370(int unused);
extern int func_124650(void);
extern int func_124EA8(void);
extern int func_124670(void);
extern int func_124578(void);
extern void func_126E40(struct S *menu, int state);
extern void func_126E58(int *menu, int state);
extern void func_126E88(int *menu);

void func_0BF550(int *menu)
{
    unsigned status;

    if (func_124558(0) == 0) {
        func_126E88(menu);
        return;
    }

    status = func_125088(D_001D3F9C);
    if (func_124370(1)) {
        func_126E40((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_124650)(0) == 0) {
        func_126E58(menu, 9);
    } else if (func_124EA8() == 0) {
        if (D_001D3FB0)
            func_126E58(menu, 0x17);
        else
            func_126E58(menu, 0x0e);
    } else if (func_124670()) {
        func_126E58(menu, 0x0b);
    } else if (((int (*)(int unused))func_124578)(0) == 0) {
        func_126E58(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_126E58(menu, 2);
            break;
        case 0:
        case 0xff:
            func_126E58(menu, 3);
            break;
        default:
            func_126E88(menu);
            break;
        }
    }
}
