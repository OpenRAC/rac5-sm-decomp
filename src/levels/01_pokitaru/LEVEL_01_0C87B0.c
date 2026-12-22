/* RAC5 role
 * Symbol: func_0C87B0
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
 * Evidence: func_133910 forwards to MEMCARD_GetSlotStatus for slot
 *   D_00200B9C, and func_132BF8 reports a busy or unready card. func_132DE0,
 *   func_132ED8, func_132EF8 and func_132E00 test single bits of one status
 *   word; func_133730 compares two words of the card control block. D_00200BB0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C87B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C87B0 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00200B9C;
extern unsigned char D_00200BB0;

extern int func_132DE0(int unused);
extern unsigned char func_133910(unsigned int slot);
extern int func_132BF8(int unused);
extern int func_132ED8(void);
extern int func_133730(void);
extern int func_132EF8(void);
extern int func_132E00(void);
extern void func_1356C8(struct S *menu, int state);
extern void func_1356E0(int *menu, int state);
extern void func_135710(int *menu);

void func_0C87B0(int *menu)
{
    unsigned status;

    if (func_132DE0(0) == 0) {
        func_135710(menu);
        return;
    }

    status = func_133910(D_00200B9C);
    if (func_132BF8(1)) {
        func_1356C8((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_132ED8)(0) == 0) {
        func_1356E0(menu, 9);
    } else if (func_133730() == 0) {
        if (D_00200BB0)
            func_1356E0(menu, 0x17);
        else
            func_1356E0(menu, 0x0e);
    } else if (func_132EF8()) {
        func_1356E0(menu, 0x0b);
    } else if (((int (*)(int unused))func_132E00)(0) == 0) {
        func_1356E0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_1356E0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_1356E0(menu, 3);
            break;
        default:
            func_135710(menu);
            break;
        }
    }
}
