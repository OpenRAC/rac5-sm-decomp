/* RAC5 role
 * Symbol: func_0B63F8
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
 * Evidence: func_10F330 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001B0094, and func_10E728 reports a busy or unready card. func_10E908,
 *   func_10E980, func_10E9A0 and func_10E928 test single bits of one status
 *   word; func_10F148 compares two words of the card control block. D_001B00A8
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B63F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B63F8 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001B0094;
extern unsigned char D_001B00A8;

extern int func_10E908(int unused);
extern unsigned char func_10F330(unsigned int slot);
extern int func_10E728(int unused);
extern int func_10E980(void);
extern int func_10F148(void);
extern int func_10E9A0(void);
extern int func_10E928(int unused);
extern void func_110A48(struct S *menu, int state);
extern void func_110A60(int *menu, int state);
extern void func_110A90(int *menu);

void func_0B63F8(int *menu)
{
    unsigned status;

    if (func_10E908(0) == 0) {
        func_110A90(menu);
        return;
    }

    status = func_10F330(D_001B0094);
    if (func_10E728(1)) {
        func_110A48((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_10E980)(0) == 0) {
        func_110A60(menu, 9);
    } else if (func_10F148() == 0) {
        if (D_001B00A8)
            func_110A60(menu, 0x17);
        else
            func_110A60(menu, 0x0e);
    } else if (func_10E9A0()) {
        func_110A60(menu, 0x0b);
    } else if (func_10E928(0) == 0) {
        func_110A60(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_110A60(menu, 2);
            break;
        case 0:
        case 0xff:
            func_110A60(menu, 3);
            break;
        default:
            func_110A90(menu);
            break;
        }
    }
}
