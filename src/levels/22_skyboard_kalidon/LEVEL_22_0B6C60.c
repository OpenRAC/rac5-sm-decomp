/* RAC5 role
 * Symbol: func_0B6C60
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
 * Evidence: func_10ADE0 forwards to MEMCARD_GetSlotStatus for slot
 *   D_0015FF1C, and func_10A0C8 reports a busy or unready card. func_10A2B0,
 *   func_10A3A8, func_10A3C8 and func_10A2D0 test single bits of one status
 *   word; func_10AC00 compares two words of the card control block. D_0015FF30
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B6C60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B6C60 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_0015FF1C;
extern unsigned char D_0015FF30;

extern int func_10A2B0(int unused);
extern unsigned char func_10ADE0(unsigned int slot);
extern int func_10A0C8(int unused);
extern int func_10A3A8(void);
extern int func_10AC00(void);
extern int func_10A3C8(void);
extern int func_10A2D0(void);
extern void func_10CB98(struct S *menu, int state);
extern void func_10CBB0(int *menu, int state);
extern void func_10CBE0(int *menu);

void func_0B6C60(int *menu)
{
    unsigned status;

    if (func_10A2B0(0) == 0) {
        func_10CBE0(menu);
        return;
    }

    status = func_10ADE0(D_0015FF1C);
    if (func_10A0C8(1)) {
        func_10CB98((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_10A3A8)(0) == 0) {
        func_10CBB0(menu, 9);
    } else if (func_10AC00() == 0) {
        if (D_0015FF30)
            func_10CBB0(menu, 0x17);
        else
            func_10CBB0(menu, 0x0e);
    } else if (func_10A3C8()) {
        func_10CBB0(menu, 0x0b);
    } else if (((int (*)(int unused))func_10A2D0)(0) == 0) {
        func_10CBB0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_10CBB0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_10CBB0(menu, 3);
            break;
        default:
            func_10CBE0(menu);
            break;
        }
    }
}
