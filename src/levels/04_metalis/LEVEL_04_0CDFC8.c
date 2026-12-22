/* RAC5 role
 * Symbol: func_0CDFC8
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
 * Evidence: func_13FD90 forwards to MEMCARD_GetSlotStatus for slot
 *   D_0021A05C, and func_13F078 reports a busy or unready card. func_13F260,
 *   func_13F358, func_13F378 and func_13F280 test single bits of one status
 *   word; func_13FBB0 compares two words of the card control block. D_0021A070
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CDFC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CDFC8 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_0021A05C;
extern unsigned char D_0021A070;

extern int func_13F260(int unused);
extern unsigned char func_13FD90(unsigned int slot);
extern int func_13F078(int unused);
extern int func_13F358(void);
extern int func_13FBB0(void);
extern int func_13F378(void);
extern int func_13F280(void);
extern void func_141B48(struct S *menu, int state);
extern void func_141B60(int *menu, int state);
extern void func_141B90(int *menu);

void func_0CDFC8(int *menu)
{
    unsigned status;

    if (func_13F260(0) == 0) {
        func_141B90(menu);
        return;
    }

    status = func_13FD90(D_0021A05C);
    if (func_13F078(1)) {
        func_141B48((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_13F358)(0) == 0) {
        func_141B60(menu, 9);
    } else if (func_13FBB0() == 0) {
        if (D_0021A070)
            func_141B60(menu, 0x17);
        else
            func_141B60(menu, 0x0e);
    } else if (func_13F378()) {
        func_141B60(menu, 0x0b);
    } else if (((int (*)(int unused))func_13F280)(0) == 0) {
        func_141B60(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_141B60(menu, 2);
            break;
        case 0:
        case 0xff:
            func_141B60(menu, 3);
            break;
        default:
            func_141B90(menu);
            break;
        }
    }
}
