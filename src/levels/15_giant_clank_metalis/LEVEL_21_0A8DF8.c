/* RAC5 role
 * Symbol: func_0A8DF8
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
 * Evidence: func_0F27D8 forwards to MEMCARD_GetSlotStatus for slot
 *   D_0015581C, and func_0F1AC0 reports a busy or unready card. func_0F1CA8,
 *   func_0F1DA0, func_0F1DC0 and func_0F1CC8 test single bits of one status
 *   word; func_0F25F8 compares two words of the card control block. D_00155830
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A8DF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A8DF8 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_0015581C;
extern unsigned char D_00155830;

extern int func_0F1CA8(int unused);
extern unsigned char func_0F27D8(unsigned int slot);
extern int func_0F1AC0(int unused);
extern int func_0F1DA0(void);
extern int func_0F25F8(void);
extern int func_0F1DC0(void);
extern int func_0F1CC8(void);
extern void func_0F4590(struct S *menu, int state);
extern void func_0F45A8(int *menu, int state);
extern void func_0F45D8(int *menu);

void func_0A8DF8(int *menu)
{
    unsigned status;

    if (func_0F1CA8(0) == 0) {
        func_0F45D8(menu);
        return;
    }

    status = func_0F27D8(D_0015581C);
    if (func_0F1AC0(1)) {
        func_0F4590((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_0F1DA0)(0) == 0) {
        func_0F45A8(menu, 9);
    } else if (func_0F25F8() == 0) {
        if (D_00155830)
            func_0F45A8(menu, 0x17);
        else
            func_0F45A8(menu, 0x0e);
    } else if (func_0F1DC0()) {
        func_0F45A8(menu, 0x0b);
    } else if (((int (*)(int unused))func_0F1CC8)(0) == 0) {
        func_0F45A8(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_0F45A8(menu, 2);
            break;
        case 0:
        case 0xff:
            func_0F45A8(menu, 3);
            break;
        default:
            func_0F45D8(menu);
            break;
        }
    }
}
