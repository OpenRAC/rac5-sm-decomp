/* RAC5 role
 * Symbol: func_0CA810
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
 * Evidence: func_136910 forwards to MEMCARD_GetSlotStatus for slot
 *   D_00214E9C, and func_135BF8 reports a busy or unready card. func_135DE0,
 *   func_135ED8, func_135EF8 and func_135E00 test single bits of one status
 *   word; func_136730 compares two words of the card control block. D_00214EB0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CA810; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CA810 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00214E9C;
extern unsigned char D_00214EB0;

extern int func_135DE0(int unused);
extern unsigned char func_136910(unsigned int slot);
extern int func_135BF8(int unused);
extern int func_135ED8(void);
extern int func_136730(void);
extern int func_135EF8(void);
extern int func_135E00(void);
extern void func_1386C8(struct S *menu, int state);
extern void func_1386E0(int *menu, int state);
extern void func_138710(int *menu);

void func_0CA810(int *menu)
{
    unsigned status;

    if (func_135DE0(0) == 0) {
        func_138710(menu);
        return;
    }

    status = func_136910(D_00214E9C);
    if (func_135BF8(1)) {
        func_1386C8((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_135ED8)(0) == 0) {
        func_1386E0(menu, 9);
    } else if (func_136730() == 0) {
        if (D_00214EB0)
            func_1386E0(menu, 0x17);
        else
            func_1386E0(menu, 0x0e);
    } else if (func_135EF8()) {
        func_1386E0(menu, 0x0b);
    } else if (((int (*)(int unused))func_135E00)(0) == 0) {
        func_1386E0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_1386E0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_1386E0(menu, 3);
            break;
        default:
            func_138710(menu);
            break;
        }
    }
}
