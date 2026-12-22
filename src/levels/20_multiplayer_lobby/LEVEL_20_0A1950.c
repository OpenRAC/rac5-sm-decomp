/* RAC5 role
 * Symbol: func_0A1950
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
 * Evidence: func_0E3468 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001112F4, and func_0E2860 reports a busy or unready card. func_0E2A40,
 *   func_0E2AB8, func_0E2AD8 and func_0E2A60 test single bits of one status
 *   word; func_0E3280 compares two words of the card control block. D_00111308
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A1950; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A1950 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001112F4;
extern unsigned char D_00111308;

extern int func_0E2A40(int unused);
extern unsigned char func_0E3468(unsigned int slot);
extern int func_0E2860(int unused);
extern int func_0E2AB8(void);
extern int func_0E3280(void);
extern int func_0E2AD8(void);
extern int func_0E2A60(int unused);
extern void func_0E4B80(struct S *menu, int state);
extern void func_0E4B98(int *menu, int state);
extern void func_0E4BC8(int *menu);

void func_0A1950(int *menu)
{
    unsigned status;

    if (func_0E2A40(0) == 0) {
        func_0E4BC8(menu);
        return;
    }

    status = func_0E3468(D_001112F4);
    if (func_0E2860(1)) {
        func_0E4B80((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_0E2AB8)(0) == 0) {
        func_0E4B98(menu, 9);
    } else if (func_0E3280() == 0) {
        if (D_00111308)
            func_0E4B98(menu, 0x17);
        else
            func_0E4B98(menu, 0x0e);
    } else if (func_0E2AD8()) {
        func_0E4B98(menu, 0x0b);
    } else if (func_0E2A60(0) == 0) {
        func_0E4B98(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_0E4B98(menu, 2);
            break;
        case 0:
        case 0xff:
            func_0E4B98(menu, 3);
            break;
        default:
            func_0E4BC8(menu);
            break;
        }
    }
}
