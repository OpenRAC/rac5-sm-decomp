/* RAC5 role
 * Symbol: func_0C30B0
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
 * Evidence: func_129FE0 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001EFA9C, and func_1292C8 reports a busy or unready card. func_1294B0,
 *   func_1295A8, func_1295C8 and func_1294D0 test single bits of one status
 *   word; func_129E00 compares two words of the card control block. D_001EFAB0
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C30B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C30B0 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001EFA9C;
extern unsigned char D_001EFAB0;

extern int func_1294B0(int unused);
extern unsigned char func_129FE0(unsigned int slot);
extern int func_1292C8(int unused);
extern int func_1295A8(void);
extern int func_129E00(void);
extern int func_1295C8(void);
extern int func_1294D0(void);
extern void func_12BD98(struct S *menu, int state);
extern void func_12BDB0(int *menu, int state);
extern void func_12BDE0(int *menu);

void func_0C30B0(int *menu)
{
    unsigned status;

    if (func_1294B0(0) == 0) {
        func_12BDE0(menu);
        return;
    }

    status = func_129FE0(D_001EFA9C);
    if (func_1292C8(1)) {
        func_12BD98((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_1295A8)(0) == 0) {
        func_12BDB0(menu, 9);
    } else if (func_129E00() == 0) {
        if (D_001EFAB0)
            func_12BDB0(menu, 0x17);
        else
            func_12BDB0(menu, 0x0e);
    } else if (func_1295C8()) {
        func_12BDB0(menu, 0x0b);
    } else if (((int (*)(int unused))func_1294D0)(0) == 0) {
        func_12BDB0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_12BDB0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_12BDB0(menu, 3);
            break;
        default:
            func_12BDE0(menu);
            break;
        }
    }
}
