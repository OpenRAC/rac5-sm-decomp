/* RAC5 role
 * Symbol: func_0B6960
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
 * Evidence: func_10FBF8 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001A2214, and func_10EFF0 reports a busy or unready card. func_10F1D0,
 *   func_10F248, func_10F268 and func_10F1F0 test single bits of one status
 *   word; func_10FA10 compares two words of the card control block. D_001A2228
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B6960; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B6960 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001A2214;
extern unsigned char D_001A2228;

extern int func_10F1D0(int unused);
extern unsigned char func_10FBF8(unsigned int slot);
extern int func_10EFF0(int unused);
extern int func_10F248(void);
extern int func_10FA10(void);
extern int func_10F268(void);
extern int func_10F1F0(int unused);
extern void func_111310(struct S *menu, int state);
extern void func_111328(int *menu, int state);
extern void func_111358(int *menu);

void func_0B6960(int *menu)
{
    unsigned status;

    if (func_10F1D0(0) == 0) {
        func_111358(menu);
        return;
    }

    status = func_10FBF8(D_001A2214);
    if (func_10EFF0(1)) {
        func_111310((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_10F248)(0) == 0) {
        func_111328(menu, 9);
    } else if (func_10FA10() == 0) {
        if (D_001A2228)
            func_111328(menu, 0x17);
        else
            func_111328(menu, 0x0e);
    } else if (func_10F268()) {
        func_111328(menu, 0x0b);
    } else if (func_10F1F0(0) == 0) {
        func_111328(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_111328(menu, 2);
            break;
        case 0:
        case 0xff:
            func_111328(menu, 3);
            break;
        default:
            func_111358(menu);
            break;
        }
    }
}
