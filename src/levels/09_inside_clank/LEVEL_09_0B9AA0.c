/* RAC5 role
 * Symbol: func_0B9AA0
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D15A8 (ResetWeaponGridView), func_0C8FF0
 *   (OpenSelectionGrid), func_0BB820 (ResetOverlayView), func_0CA358
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B9AA0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B9AA0 */
extern float D_001E681C;
extern float D_001E6820;
extern char D_00310210[];
extern void func_0C24B8(float x, float y);
extern void func_0C24D0(void *setup);
extern void func_0C25B8(void);
extern int D_003101C0;
extern void func_0C1B88(void);
extern void func_0D15A8(void);
extern void func_0BF460(void);
extern void func_0C6D58(void);
extern void func_0C7308(void);
extern void func_0BD468(void);
extern void func_0BDCC8(void);
extern void func_0CD9D8(void);
extern void func_0C8FF0(void);
extern void func_0D1D00(void);
extern void func_0D2410(void);
extern void func_0D2EA8(void);
extern void func_0D3230(void);
extern void func_0BB820(void);
extern void func_0BC230(void);
extern void func_0C0AC0(void);
extern void func_0C0B90(void);
extern void func_0C1558(void);
extern void func_0C3C08(void);
extern void func_0C6FB0(void);
extern void func_0C18A8(void);
extern void func_0C6630(void);
extern void func_0C7108(void);
extern void func_0C0FD0(void);
extern void func_0C9298(void);
extern void func_0C9800(void);
extern void func_0CA358(void);
extern void func_0CB8C0(void);
extern void func_0CC010(void);
extern void func_0CF548(void);
extern void func_0C2080(void);
extern void func_0D3780(void);
extern void func_0BFDB8(void);
extern void func_0BDD78(void);

void func_0B9AA0(void)
{
    switch (D_003101C0) {
    case 3:
        func_0C1B88();
        break;
    case 2:
        func_0C24B8(D_001E681C, D_001E6820);
        func_0C24D0(D_00310210);
        func_0C25B8();
        break;
    case 4:
        func_0D15A8();
        break;
    case 5:
        func_0BF460();
        break;
    case 6:
        func_0C6D58();
        break;
    case 1:
        func_0C7308();
        break;
    case 7:
        func_0BD468();
        break;
    case 8:
        func_0BDCC8();
        break;
    case 9:
    case 18:
        func_0CD9D8();
        break;
    case 10:
        func_0C8FF0();
        break;
    case 11:
        func_0D1D00();
        break;
    case 21:
        func_0D2410();
        break;
    case 22:
        func_0D2EA8();
        break;
    case 24:
        func_0D3230();
        break;
    case 12:
        func_0BB820();
        break;
    case 20:
        func_0BC230();
        break;
    case 13:
        func_0C0AC0();
        break;
    case 26:
        func_0C0B90();
        break;
    case 27:
        func_0C1558();
        break;
    case 56:
        func_0C3C08();
        break;
    case 34:
        func_0C6FB0();
        break;
    case 35:
        func_0C18A8();
        break;
    case 38:
        func_0C6630();
        break;
    case 37:
        func_0C7108();
        break;
    case 28:
        func_0C0FD0();
        break;
    case 29:
        func_0C9298();
        break;
    case 30:
        func_0C9800();
        break;
    case 31:
        func_0CA358();
        break;
    case 32:
        func_0CB8C0();
        break;
    case 33:
        func_0CC010();
        break;
    case 14:
        func_0CF548();
        break;
    case 15:
        func_0C2080();
        break;
    case 19:
        func_0D3780();
        break;
    case 16:
        func_0BFDB8();
        break;
    case 17:
        func_0BDD78();
        break;
        break;
    }
}
