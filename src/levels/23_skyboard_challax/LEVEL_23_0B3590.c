/* RAC5 role
 * Symbol: func_0B3590
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0CB128 (ResetWeaponGridView), func_0C2B78
 *   (OpenSelectionGrid), func_0B5310 (ResetOverlayView), func_0C3EE0
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B3590; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B3590 */
extern float D_001CFE1C;
extern float D_001CFE20;
extern char D_002F9ED0[];
extern void func_0BBFA8(float x, float y);
extern void func_0BBFC0(void *setup);
extern void func_0BC0A8(void);
extern int D_002F9E80;
extern void func_0BB678(void);
extern void func_0CB128(void);
extern void func_0B8F50(void);
extern void func_0C0848(void);
extern void func_0C0E90(void);
extern void func_0B6F58(void);
extern void func_0B77B8(void);
extern void func_0C7558(void);
extern void func_0C2B78(void);
extern void func_0CB880(void);
extern void func_0CBF90(void);
extern void func_0CCA28(void);
extern void func_0CCDB0(void);
extern void func_0B5310(void);
extern void func_0B5D20(void);
extern void func_0BA5B0(void);
extern void func_0BA680(void);
extern void func_0BB048(void);
extern void func_0BD6F8(void);
extern void func_0C0AA0(void);
extern void func_0BB398(void);
extern void func_0C0120(void);
extern void func_0C0C80(void);
extern void func_0BAAC0(void);
extern void func_0C2E20(void);
extern void func_0C3388(void);
extern void func_0C3EE0(void);
extern void func_0C5448(void);
extern void func_0C5B98(void);
extern void func_0C90C8(void);
extern void func_0BBB70(void);
extern void func_0CD300(void);
extern void func_0B98A8(void);
extern void func_0B7868(void);

void func_0B3590(void)
{
    switch (D_002F9E80) {
    case 3:
        func_0BB678();
        break;
    case 2:
        func_0BBFA8(D_001CFE1C, D_001CFE20);
        func_0BBFC0(D_002F9ED0);
        func_0BC0A8();
        break;
    case 4:
        func_0CB128();
        break;
    case 5:
        func_0B8F50();
        break;
    case 6:
        func_0C0848();
        break;
    case 1:
        func_0C0E90();
        break;
    case 7:
        func_0B6F58();
        break;
    case 8:
        func_0B77B8();
        break;
    case 9:
    case 18:
        func_0C7558();
        break;
    case 10:
        func_0C2B78();
        break;
    case 11:
        func_0CB880();
        break;
    case 21:
        func_0CBF90();
        break;
    case 22:
        func_0CCA28();
        break;
    case 24:
        func_0CCDB0();
        break;
    case 12:
        func_0B5310();
        break;
    case 20:
        func_0B5D20();
        break;
    case 13:
        func_0BA5B0();
        break;
    case 26:
        func_0BA680();
        break;
    case 27:
        func_0BB048();
        break;
    case 56:
        func_0BD6F8();
        break;
    case 34:
        func_0C0AA0();
        break;
    case 35:
        func_0BB398();
        break;
    case 38:
        func_0C0120();
        break;
    case 37:
        func_0C0C80();
        break;
    case 28:
        func_0BAAC0();
        break;
    case 29:
        func_0C2E20();
        break;
    case 30:
        func_0C3388();
        break;
    case 31:
        func_0C3EE0();
        break;
    case 32:
        func_0C5448();
        break;
    case 33:
        func_0C5B98();
        break;
    case 14:
        func_0C90C8();
        break;
    case 15:
        func_0BBB70();
        break;
    case 19:
        func_0CD300();
        break;
    case 16:
        func_0B98A8();
        break;
    case 17:
        func_0B7868();
        break;
        break;
    }
}
