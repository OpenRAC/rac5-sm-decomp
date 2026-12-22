/* RAC5 role
 * Symbol: func_0BE850
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D6358 (ResetWeaponGridView), func_0CDDA0
 *   (OpenSelectionGrid), func_0C05D0 (ResetOverlayView), func_0CF108
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0BE850; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0BE850 */
extern float D_00210D1C;
extern float D_00210D20;
extern char D_0033E390[];
extern void func_0C7268(float x, float y);
extern void func_0C7280(void *setup);
extern void func_0C7368(void);
extern int D_0033E340;
extern void func_0C6938(void);
extern void func_0D6358(void);
extern void func_0C4210(void);
extern void func_0CBB08(void);
extern void func_0CC0B8(void);
extern void func_0C2218(void);
extern void func_0C2A78(void);
extern void func_0D2788(void);
extern void func_0CDDA0(void);
extern void func_0D6AB0(void);
extern void func_0D71C0(void);
extern void func_0D7C58(void);
extern void func_0D7FE0(void);
extern void func_0C05D0(void);
extern void func_0C0FE0(void);
extern void func_0C5870(void);
extern void func_0C5940(void);
extern void func_0C6308(void);
extern void func_0C89B8(void);
extern void func_0CBD60(void);
extern void func_0C6658(void);
extern void func_0CB3E0(void);
extern void func_0CBEB8(void);
extern void func_0C5D80(void);
extern void func_0CE048(void);
extern void func_0CE5B0(void);
extern void func_0CF108(void);
extern void func_0D0670(void);
extern void func_0D0DC0(void);
extern void func_0D42F8(void);
extern void func_0C6E30(void);
extern void func_0D8530(void);
extern void func_0C4B68(void);
extern void func_0C2B28(void);

void func_0BE850(void)
{
    switch (D_0033E340) {
    case 3:
        func_0C6938();
        break;
    case 2:
        func_0C7268(D_00210D1C, D_00210D20);
        func_0C7280(D_0033E390);
        func_0C7368();
        break;
    case 4:
        func_0D6358();
        break;
    case 5:
        func_0C4210();
        break;
    case 6:
        func_0CBB08();
        break;
    case 1:
        func_0CC0B8();
        break;
    case 7:
        func_0C2218();
        break;
    case 8:
        func_0C2A78();
        break;
    case 9:
    case 18:
        func_0D2788();
        break;
    case 10:
        func_0CDDA0();
        break;
    case 11:
        func_0D6AB0();
        break;
    case 21:
        func_0D71C0();
        break;
    case 22:
        func_0D7C58();
        break;
    case 24:
        func_0D7FE0();
        break;
    case 12:
        func_0C05D0();
        break;
    case 20:
        func_0C0FE0();
        break;
    case 13:
        func_0C5870();
        break;
    case 26:
        func_0C5940();
        break;
    case 27:
        func_0C6308();
        break;
    case 56:
        func_0C89B8();
        break;
    case 34:
        func_0CBD60();
        break;
    case 35:
        func_0C6658();
        break;
    case 38:
        func_0CB3E0();
        break;
    case 37:
        func_0CBEB8();
        break;
    case 28:
        func_0C5D80();
        break;
    case 29:
        func_0CE048();
        break;
    case 30:
        func_0CE5B0();
        break;
    case 31:
        func_0CF108();
        break;
    case 32:
        func_0D0670();
        break;
    case 33:
        func_0D0DC0();
        break;
    case 14:
        func_0D42F8();
        break;
    case 15:
        func_0C6E30();
        break;
    case 19:
        func_0D8530();
        break;
    case 16:
        func_0C4B68();
        break;
    case 17:
        func_0C2B28();
        break;
        break;
    }
}
