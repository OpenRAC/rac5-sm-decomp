/* RAC5 role
 * Symbol: func_0C6D58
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
 * Evidence: func_12F288 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001EFF1C, and func_12E570 reports a busy or unready card. func_12E758,
 *   func_12E850, func_12E870 and func_12E778 test single bits of one status
 *   word; func_12F0A8 compares two words of the card control block. D_001EFF30
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C6D58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C6D58 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001EFF1C;
extern unsigned char D_001EFF30;

extern int func_12E758(int unused);
extern unsigned char func_12F288(unsigned int slot);
extern int func_12E570(int unused);
extern int func_12E850(void);
extern int func_12F0A8(void);
extern int func_12E870(void);
extern int func_12E778(void);
extern void func_131040(struct S *menu, int state);
extern void func_131058(int *menu, int state);
extern void func_131088(int *menu);

void func_0C6D58(int *menu)
{
    unsigned status;

    if (func_12E758(0) == 0) {
        func_131088(menu);
        return;
    }

    status = func_12F288(D_001EFF1C);
    if (func_12E570(1)) {
        func_131040((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_12E850)(0) == 0) {
        func_131058(menu, 9);
    } else if (func_12F0A8() == 0) {
        if (D_001EFF30)
            func_131058(menu, 0x17);
        else
            func_131058(menu, 0x0e);
    } else if (func_12E870()) {
        func_131058(menu, 0x0b);
    } else if (((int (*)(int unused))func_12E778)(0) == 0) {
        func_131058(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_131058(menu, 2);
            break;
        case 0:
        case 0xff:
            func_131058(menu, 3);
            break;
        default:
            func_131088(menu);
            break;
        }
    }
}
