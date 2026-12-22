/* RAC5 role
 * Symbol: func_0C9BF0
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
 * Evidence: func_131790 forwards to MEMCARD_GetSlotStatus for slot
 *   D_00209B9C, and func_130A58 reports a busy or unready card. func_130C40,
 *   func_130D38, func_130D58 and func_130C60 test single bits of one status
 *   word; func_1315B0 compares two words of the card control block. D_00209BB0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C9BF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C9BF0 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00209B9C;
extern unsigned char D_00209BB0;

extern int func_130C40(int unused);
extern unsigned char func_131790(unsigned int slot);
extern int func_130A58(int unused);
extern int func_130D38(void);
extern int func_1315B0(void);
extern int func_130D58(void);
extern int func_130C60(void);
extern void func_133548(struct S *menu, int state);
extern void func_133560(int *menu, int state);
extern void func_133590(int *menu);

void func_0C9BF0(int *menu)
{
    unsigned status;

    if (func_130C40(0) == 0) {
        func_133590(menu);
        return;
    }

    status = func_131790(D_00209B9C);
    if (func_130A58(1)) {
        func_133548((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_130D38)(0) == 0) {
        func_133560(menu, 9);
    } else if (func_1315B0() == 0) {
        if (D_00209BB0)
            func_133560(menu, 0x17);
        else
            func_133560(menu, 0x0e);
    } else if (func_130D58()) {
        func_133560(menu, 0x0b);
    } else if (((int (*)(int unused))func_130C60)(0) == 0) {
        func_133560(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_133560(menu, 2);
            break;
        case 0:
        case 0xff:
            func_133560(menu, 3);
            break;
        default:
            func_133590(menu);
            break;
        }
    }
}
