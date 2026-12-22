/* RAC5 role
 * Symbol: func_0CF0C0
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
 * Evidence: func_139CC0 forwards to MEMCARD_GetSlotStatus for slot
 *   D_00215B5C, and func_138FA8 reports a busy or unready card. func_139190,
 *   func_139288, func_1392A8 and func_1391B0 test single bits of one status
 *   word; func_139AE0 compares two words of the card control block. D_00215B70
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CF0C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CF0C0 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00215B5C;
extern unsigned char D_00215B70;

extern int func_139190(int unused);
extern unsigned char func_139CC0(unsigned int slot);
extern int func_138FA8(int unused);
extern int func_139288(void);
extern int func_139AE0(void);
extern int func_1392A8(void);
extern int func_1391B0(void);
extern void func_13BA78(struct S *menu, int state);
extern void func_13BA90(int *menu, int state);
extern void func_13BAC0(int *menu);

void func_0CF0C0(int *menu)
{
    unsigned status;

    if (func_139190(0) == 0) {
        func_13BAC0(menu);
        return;
    }

    status = func_139CC0(D_00215B5C);
    if (func_138FA8(1)) {
        func_13BA78((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_139288)(0) == 0) {
        func_13BA90(menu, 9);
    } else if (func_139AE0() == 0) {
        if (D_00215B70)
            func_13BA90(menu, 0x17);
        else
            func_13BA90(menu, 0x0e);
    } else if (func_1392A8()) {
        func_13BA90(menu, 0x0b);
    } else if (((int (*)(int unused))func_1391B0)(0) == 0) {
        func_13BA90(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_13BA90(menu, 2);
            break;
        case 0:
        case 0xff:
            func_13BA90(menu, 3);
            break;
        default:
            func_13BAC0(menu);
            break;
        }
    }
}
