/* RAC5 role
 * Symbol: func_0C2078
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
 * Evidence: func_129410 forwards to MEMCARD_GetSlotStatus for slot
 *   D_001D181C, and func_1286F8 reports a busy or unready card. func_1288E0,
 *   func_1289D8, func_1289F8 and func_128900 test single bits of one status
 *   word; func_129230 compares two words of the card control block. D_001D1830
 *   chooses between states 23 and 14. The screens behind the state numbers are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C2078; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C2078 */
/* FRONTEND:0x0187E8, 348 bytes. Memory card menu state selection: runs a check, then picks a menu state from the card status. */
struct S;

extern unsigned int D_001D181C;
extern unsigned char D_001D1830;

extern int func_1288E0(int unused);
extern unsigned char func_129410(unsigned int slot);
extern int func_1286F8(int unused);
extern int func_1289D8(void);
extern int func_129230(void);
extern int func_1289F8(void);
extern int func_128900(void);
extern void func_12B1C8(struct S *menu, int state);
extern void func_12B1E0(int *menu, int state);
extern void func_12B210(int *menu);

void func_0C2078(int *menu)
{
    unsigned status;

    if (func_1288E0(0) == 0) {
        func_12B210(menu);
        return;
    }

    status = func_129410(D_001D181C);
    if (func_1286F8(1)) {
        func_12B1C8((struct S *)menu, 0x1c);
    } else if (((int (*)(int unused))func_1289D8)(0) == 0) {
        func_12B1E0(menu, 9);
    } else if (func_129230() == 0) {
        if (D_001D1830)
            func_12B1E0(menu, 0x17);
        else
            func_12B1E0(menu, 0x0e);
    } else if (func_1289F8()) {
        func_12B1E0(menu, 0x0b);
    } else if (((int (*)(int unused))func_128900)(0) == 0) {
        func_12B1E0(menu, 7);
    } else {
        switch (status) {
        case 1:
            func_12B1E0(menu, 2);
            break;
        case 0:
        case 0xff:
            func_12B1E0(menu, 3);
            break;
        default:
            func_12B210(menu);
            break;
        }
    }
}
