/* RAC5 role
 * Symbol: func_0B6CF8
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
 * Evidence: func_110D20 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001AFD94, and func_110118 reports a busy or unready card. func_1102F8,
 *   func_110370, func_110390 and func_110318 test single bits of one status
 *   word; func_110B38 compares two words of the card control block. D_001AFDA8
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B6CF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B6CF8 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001AFD94;
extern unsigned char D_001AFDA8;

extern int func_1102F8(int unused);
extern unsigned char func_110D20(unsigned int slot);
extern int func_110118(int unused);
extern int func_110370(void);
extern int func_110B38(void);
extern int func_110390(void);
extern int func_110318(int unused);
extern void func_112438(struct S *menu, int state);
extern void func_112450(int *menu, int state);
extern void func_112480(int *menu);

void func_0B6CF8(int *menu)
{
    unsigned status;

    if (func_1102F8(0) == 0) {
        func_112480(menu);
        return;
    }

    status = func_110D20(D_001AFD94);
    if (func_110118(1)) {
        func_112438((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_110370)(0) == 0) {
        func_112450(menu, 9);
    } else if (func_110B38() == 0) {
        if (D_001AFDA8)
            func_112450(menu, 0x17);
        else
            func_112450(menu, 0x0e);
    } else if (func_110390()) {
        func_112450(menu, 0x0b);
    } else if (func_110318(0) == 0) {
        func_112450(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_112450(menu, 2);
            break;
        case 0:
        case 0xff:
            func_112450(menu, 3);
            break;
        default:
            func_112480(menu);
            break;
        }
    }
}
