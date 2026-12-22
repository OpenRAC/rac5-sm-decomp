/* RAC5 role
 * Symbol: func_0C2008
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D9B90 (ResetWeaponGridView), func_0D15D8
 *   (OpenSelectionGrid), func_0C3D88 (ResetOverlayView), func_0D2940
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C2008; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C2008 */
extern float D_00215EDC;
extern float D_00215EE0;
extern char D_00343290[];
extern void func_0CAA20(float x, float y);
extern void func_0CAA38(void *setup);
extern void func_0CAB20(void);
extern int D_00343240;
extern void func_0CA0F0(void);
extern void func_0D9B90(void);
extern void func_0C79C8(void);
extern void func_0CF2C0(void);
extern void func_0CF870(void);
extern void func_0C59D0(void);
extern void func_0C6230(void);
extern void func_0D5FC0(void);
extern void func_0D15D8(void);
extern void func_0DA2F8(void);
extern void func_0DAA08(void);
extern void func_0DB4A0(void);
extern void func_0DB828(void);
extern void func_0C3D88(void);
extern void func_0C4798(void);
extern void func_0C9028(void);
extern void func_0C90F8(void);
extern void func_0C9AC0(void);
extern void func_0CC170(void);
extern void func_0CF518(void);
extern void func_0C9E10(void);
extern void func_0CEB98(void);
extern void func_0CF670(void);
extern void func_0C9538(void);
extern void func_0D1880(void);
extern void func_0D1DE8(void);
extern void func_0D2940(void);
extern void func_0D3EA8(void);
extern void func_0D45F8(void);
extern void func_0D7B30(void);
extern void func_0CA5E8(void);
extern void func_0DBD78(void);
extern void func_0C8320(void);
extern void func_0C62E0(void);

void func_0C2008(void)
{
    switch (D_00343240) {
    case 3:
        func_0CA0F0();
        break;
    case 2:
        func_0CAA20(D_00215EDC, D_00215EE0);
        func_0CAA38(D_00343290);
        func_0CAB20();
        break;
    case 4:
        func_0D9B90();
        break;
    case 5:
        func_0C79C8();
        break;
    case 6:
        func_0CF2C0();
        break;
    case 1:
        func_0CF870();
        break;
    case 7:
        func_0C59D0();
        break;
    case 8:
        func_0C6230();
        break;
    case 9:
    case 18:
        func_0D5FC0();
        break;
    case 10:
        func_0D15D8();
        break;
    case 11:
        func_0DA2F8();
        break;
    case 21:
        func_0DAA08();
        break;
    case 22:
        func_0DB4A0();
        break;
    case 24:
        func_0DB828();
        break;
    case 12:
        func_0C3D88();
        break;
    case 20:
        func_0C4798();
        break;
    case 13:
        func_0C9028();
        break;
    case 26:
        func_0C90F8();
        break;
    case 27:
        func_0C9AC0();
        break;
    case 56:
        func_0CC170();
        break;
    case 34:
        func_0CF518();
        break;
    case 35:
        func_0C9E10();
        break;
    case 38:
        func_0CEB98();
        break;
    case 37:
        func_0CF670();
        break;
    case 28:
        func_0C9538();
        break;
    case 29:
        func_0D1880();
        break;
    case 30:
        func_0D1DE8();
        break;
    case 31:
        func_0D2940();
        break;
    case 32:
        func_0D3EA8();
        break;
    case 33:
        func_0D45F8();
        break;
    case 14:
        func_0D7B30();
        break;
    case 15:
        func_0CA5E8();
        break;
    case 19:
        func_0DBD78();
        break;
    case 16:
        func_0C8320();
        break;
    case 17:
        func_0C62E0();
        break;
        break;
    }
}
