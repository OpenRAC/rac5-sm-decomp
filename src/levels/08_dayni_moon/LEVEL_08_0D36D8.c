/* RAC5 role
 * Symbol: func_0D36D8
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
 * Evidence: func_144E48 forwards to MEMCARD_GetSlotStatus for slot
 *   D_00249A5C, and func_144130 reports a busy or unready card. func_144318,
 *   func_144410, func_144430 and func_144338 test single bits of one status
 *   word; func_144C68 compares two words of the card control block. D_00249A70
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D36D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D36D8 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_00249A5C;
extern unsigned char D_00249A70;

extern int func_144318(int unused);
extern unsigned char func_144E48(unsigned int slot);
extern int func_144130(int unused);
extern int func_144410(void);
extern int func_144C68(void);
extern int func_144430(void);
extern int func_144338(void);
extern void func_146C00(struct S *menu, int state);
extern void func_146C18(int *menu, int state);
extern void func_146C48(int *menu);

void func_0D36D8(int *menu)
{
    unsigned status;

    if (func_144318(0) == 0) {
        func_146C48(menu);
        return;
    }

    status = func_144E48(D_00249A5C);
    if (func_144130(1)) {
        func_146C00((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_144410)(0) == 0) {
        func_146C18(menu, 9);
    } else if (func_144C68() == 0) {
        if (D_00249A70)
            func_146C18(menu, 0x17);
        else
            func_146C18(menu, 0x0e);
    } else if (func_144430()) {
        func_146C18(menu, 0x0b);
    } else if (((int (*)(int unused))func_144338)(0) == 0) {
        func_146C18(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_146C18(menu, 2);
            break;
        case 0:
        case 0xff:
            func_146C18(menu, 3);
            break;
        default:
            func_146C48(menu);
            break;
        }
    }
}
