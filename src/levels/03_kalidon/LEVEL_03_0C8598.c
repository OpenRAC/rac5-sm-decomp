/* RAC5 role
 * Symbol: func_0C8598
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
 * Evidence: func_131CD8 forwards to MEMCARD_GetSlotStatus for slot
 *   D_0021921C, and func_130FC0 reports a busy or unready card. func_1311A8,
 *   func_1312A0, func_1312C0 and func_1311C8 test single bits of one status
 *   word; func_131AF8 compares two words of the card control block. D_00219230
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C8598; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C8598 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_0021921C;
extern unsigned char D_00219230;

extern int func_1311A8(int unused);
extern unsigned char func_131CD8(unsigned int slot);
extern int func_130FC0(int unused);
extern int func_1312A0(void);
extern int func_131AF8(void);
extern int func_1312C0(void);
extern int func_1311C8(void);
extern void func_133A90(struct S *menu, int state);
extern void func_133AA8(int *menu, int state);
extern void func_133AD8(int *menu);

void func_0C8598(int *menu)
{
    unsigned status;

    if (func_1311A8(0) == 0) {
        func_133AD8(menu);
        return;
    }

    status = func_131CD8(D_0021921C);
    if (func_130FC0(1)) {
        func_133A90((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_1312A0)(0) == 0) {
        func_133AA8(menu, 9);
    } else if (func_131AF8() == 0) {
        if (D_00219230)
            func_133AA8(menu, 0x17);
        else
            func_133AA8(menu, 0x0e);
    } else if (func_1312C0()) {
        func_133AA8(menu, 0x0b);
    } else if (((int (*)(int unused))func_1311C8)(0) == 0) {
        func_133AA8(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_133AA8(menu, 2);
            break;
        case 0:
        case 0xff:
            func_133AA8(menu, 3);
            break;
        default:
            func_133AD8(menu);
            break;
        }
    }
}
