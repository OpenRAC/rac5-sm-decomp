/* RAC5 role
 * Symbol: func_0B7420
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
 * Evidence: func_110680 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001AEC14, and func_10FA78 reports a busy or unready card. func_10FC58,
 *   func_10FCD0, func_10FCF0 and func_10FC78 test single bits of one status
 *   word; func_110498 compares two words of the card control block. D_001AEC28
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B7420; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B7420 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001AEC14;
extern unsigned char D_001AEC28;

extern int func_10FC58(int unused);
extern unsigned char func_110680(unsigned int slot);
extern int func_10FA78(int unused);
extern int func_10FCD0(void);
extern int func_110498(void);
extern int func_10FCF0(void);
extern int func_10FC78(int unused);
extern void func_111D98(struct S *menu, int state);
extern void func_111DB0(int *menu, int state);
extern void func_111DE0(int *menu);

void func_0B7420(int *menu)
{
    unsigned status;

    if (func_10FC58(0) == 0) {
        func_111DE0(menu);
        return;
    }

    status = func_110680(D_001AEC14);
    if (func_10FA78(1)) {
        func_111D98((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_10FCD0)(0) == 0) {
        func_111DB0(menu, 9);
    } else if (func_110498() == 0) {
        if (D_001AEC28)
            func_111DB0(menu, 0x17);
        else
            func_111DB0(menu, 0x0e);
    } else if (func_10FCF0()) {
        func_111DB0(menu, 0x0b);
    } else if (func_10FC78(0) == 0) {
        func_111DB0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_111DB0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_111DB0(menu, 3);
            break;
        default:
            func_111DE0(menu);
            break;
        }
    }
}
