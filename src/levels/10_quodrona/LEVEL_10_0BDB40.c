/* RAC5 role
 * Symbol: func_0BDB40
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D5738 (ResetWeaponGridView), func_0CD180
 *   (OpenSelectionGrid), func_0BF8C0 (ResetOverlayView), func_0CE4E8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BDB40; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BDB40 */
extern float D_00205A1C;
extern float D_00205A20;
extern char D_00331E90[];
extern void func_0C6580(float x, float y);
extern void func_0C6598(void *setup);
extern void func_0C6680(void);
extern int D_00331E40;
extern void func_0C5C28(void);
extern void func_0D5738(void);
extern void func_0C3500(void);
extern void func_0CAEE8(void);
extern void func_0CB498(void);
extern void func_0C1508(void);
extern void func_0C1D68(void);
extern void func_0D1B68(void);
extern void func_0CD180(void);
extern void func_0D5E90(void);
extern void func_0D65A0(void);
extern void func_0D7038(void);
extern void func_0D73C0(void);
extern void func_0BF8C0(void);
extern void func_0C02D0(void);
extern void func_0C4B60(void);
extern void func_0C4C30(void);
extern void func_0C55F8(void);
extern void func_0C7CD0(void);
extern void func_0CB140(void);
extern void func_0C5948(void);
extern void func_0CA7C0(void);
extern void func_0CB298(void);
extern void func_0C5070(void);
extern void func_0CD428(void);
extern void func_0CD990(void);
extern void func_0CE4E8(void);
extern void func_0CFA50(void);
extern void func_0D01A0(void);
extern void func_0D36D8(void);
extern void func_0C6148(void);
extern void func_0D7910(void);
extern void func_0C3E58(void);
extern void func_0C1E18(void);

void func_0BDB40(void)
{
    switch (D_00331E40) {
    case 3:
        func_0C5C28();
        break;
    case 2:
        func_0C6580(D_00205A1C, D_00205A20);
        func_0C6598(D_00331E90);
        func_0C6680();
        break;
    case 4:
        func_0D5738();
        break;
    case 5:
        func_0C3500();
        break;
    case 6:
        func_0CAEE8();
        break;
    case 1:
        func_0CB498();
        break;
    case 7:
        func_0C1508();
        break;
    case 8:
        func_0C1D68();
        break;
    case 9:
    case 18:
        func_0D1B68();
        break;
    case 10:
        func_0CD180();
        break;
    case 11:
        func_0D5E90();
        break;
    case 21:
        func_0D65A0();
        break;
    case 22:
        func_0D7038();
        break;
    case 24:
        func_0D73C0();
        break;
    case 12:
        func_0BF8C0();
        break;
    case 20:
        func_0C02D0();
        break;
    case 13:
        func_0C4B60();
        break;
    case 26:
        func_0C4C30();
        break;
    case 27:
        func_0C55F8();
        break;
    case 56:
        func_0C7CD0();
        break;
    case 34:
        func_0CB140();
        break;
    case 35:
        func_0C5948();
        break;
    case 38:
        func_0CA7C0();
        break;
    case 37:
        func_0CB298();
        break;
    case 28:
        func_0C5070();
        break;
    case 29:
        func_0CD428();
        break;
    case 30:
        func_0CD990();
        break;
    case 31:
        func_0CE4E8();
        break;
    case 32:
        func_0CFA50();
        break;
    case 33:
        func_0D01A0();
        break;
    case 14:
        func_0D36D8();
        break;
    case 15:
        func_0C6148();
        break;
    case 19:
        func_0D7910();
        break;
    case 16:
        func_0C3E58();
        break;
    case 17:
        func_0C1E18();
        break;
        break;
    }
}
