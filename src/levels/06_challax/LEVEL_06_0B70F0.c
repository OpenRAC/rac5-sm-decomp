/* RAC5 role
 * Symbol: func_0B70F0
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0CEBF8 (ResetWeaponGridView), func_0C6640
 *   (OpenSelectionGrid), func_0B8E70 (ResetOverlayView), func_0C79A8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B70F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B70F0 */
extern float D_001EB91C;
extern float D_001EB920;
extern char D_00315810[];
extern void func_0BFB08(float x, float y);
extern void func_0BFB20(void *setup);
extern void func_0BFC08(void);
extern int D_003157C0;
extern void func_0BF1D8(void);
extern void func_0CEBF8(void);
extern void func_0BCAB0(void);
extern void func_0C43A8(void);
extern void func_0C4958(void);
extern void func_0BAAB8(void);
extern void func_0BB318(void);
extern void func_0CB028(void);
extern void func_0C6640(void);
extern void func_0CF350(void);
extern void func_0CFA60(void);
extern void func_0D04F8(void);
extern void func_0D0880(void);
extern void func_0B8E70(void);
extern void func_0B9880(void);
extern void func_0BE110(void);
extern void func_0BE1E0(void);
extern void func_0BEBA8(void);
extern void func_0C1258(void);
extern void func_0C4600(void);
extern void func_0BEEF8(void);
extern void func_0C3C80(void);
extern void func_0C4758(void);
extern void func_0BE620(void);
extern void func_0C68E8(void);
extern void func_0C6E50(void);
extern void func_0C79A8(void);
extern void func_0C8F10(void);
extern void func_0C9660(void);
extern void func_0CCB98(void);
extern void func_0BF6D0(void);
extern void func_0D0DD0(void);
extern void func_0BD408(void);
extern void func_0BB3C8(void);

void func_0B70F0(void)
{
    switch (D_003157C0) {
    case 3:
        func_0BF1D8();
        break;
    case 2:
        func_0BFB08(D_001EB91C, D_001EB920);
        func_0BFB20(D_00315810);
        func_0BFC08();
        break;
    case 4:
        func_0CEBF8();
        break;
    case 5:
        func_0BCAB0();
        break;
    case 6:
        func_0C43A8();
        break;
    case 1:
        func_0C4958();
        break;
    case 7:
        func_0BAAB8();
        break;
    case 8:
        func_0BB318();
        break;
    case 9:
    case 18:
        func_0CB028();
        break;
    case 10:
        func_0C6640();
        break;
    case 11:
        func_0CF350();
        break;
    case 21:
        func_0CFA60();
        break;
    case 22:
        func_0D04F8();
        break;
    case 24:
        func_0D0880();
        break;
    case 12:
        func_0B8E70();
        break;
    case 20:
        func_0B9880();
        break;
    case 13:
        func_0BE110();
        break;
    case 26:
        func_0BE1E0();
        break;
    case 27:
        func_0BEBA8();
        break;
    case 56:
        func_0C1258();
        break;
    case 34:
        func_0C4600();
        break;
    case 35:
        func_0BEEF8();
        break;
    case 38:
        func_0C3C80();
        break;
    case 37:
        func_0C4758();
        break;
    case 28:
        func_0BE620();
        break;
    case 29:
        func_0C68E8();
        break;
    case 30:
        func_0C6E50();
        break;
    case 31:
        func_0C79A8();
        break;
    case 32:
        func_0C8F10();
        break;
    case 33:
        func_0C9660();
        break;
    case 14:
        func_0CCB98();
        break;
    case 15:
        func_0BF6D0();
        break;
    case 19:
        func_0D0DD0();
        break;
    case 16:
        func_0BD408();
        break;
    case 17:
        func_0BB3C8();
        break;
        break;
    }
}
