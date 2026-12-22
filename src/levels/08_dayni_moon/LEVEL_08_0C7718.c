/* RAC5 role
 * Symbol: func_0C7718
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0DF2A0 (ResetWeaponGridView), func_0D6CE8
 *   (OpenSelectionGrid), func_0C9498 (ResetOverlayView), func_0D8050
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C7718; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C7718 */
extern float D_002458DC;
extern float D_002458E0;
extern char D_00377D10[];
extern void func_0D0130(float x, float y);
extern void func_0D0148(void *setup);
extern void func_0D0230(void);
extern int D_00377CC0;
extern void func_0CF800(void);
extern void func_0DF2A0(void);
extern void func_0CD0D8(void);
extern void func_0D49D0(void);
extern void func_0D4F80(void);
extern void func_0CB0E0(void);
extern void func_0CB940(void);
extern void func_0DB6D0(void);
extern void func_0D6CE8(void);
extern void func_0DFA08(void);
extern void func_0E0118(void);
extern void func_0E0BB0(void);
extern void func_0E0F38(void);
extern void func_0C9498(void);
extern void func_0C9EA8(void);
extern void func_0CE738(void);
extern void func_0CE808(void);
extern void func_0CF1D0(void);
extern void func_0D1880(void);
extern void func_0D4C28(void);
extern void func_0CF520(void);
extern void func_0D42A8(void);
extern void func_0D4D80(void);
extern void func_0CEC48(void);
extern void func_0D6F90(void);
extern void func_0D74F8(void);
extern void func_0D8050(void);
extern void func_0D95B8(void);
extern void func_0D9D08(void);
extern void func_0DD240(void);
extern void func_0CFCF8(void);
extern void func_0E1488(void);
extern void func_0CDA30(void);
extern void func_0CB9F0(void);

void func_0C7718(void)
{
    switch (D_00377CC0) {
    case 3:
        func_0CF800();
        break;
    case 2:
        func_0D0130(D_002458DC, D_002458E0);
        func_0D0148(D_00377D10);
        func_0D0230();
        break;
    case 4:
        func_0DF2A0();
        break;
    case 5:
        func_0CD0D8();
        break;
    case 6:
        func_0D49D0();
        break;
    case 1:
        func_0D4F80();
        break;
    case 7:
        func_0CB0E0();
        break;
    case 8:
        func_0CB940();
        break;
    case 9:
    case 18:
        func_0DB6D0();
        break;
    case 10:
        func_0D6CE8();
        break;
    case 11:
        func_0DFA08();
        break;
    case 21:
        func_0E0118();
        break;
    case 22:
        func_0E0BB0();
        break;
    case 24:
        func_0E0F38();
        break;
    case 12:
        func_0C9498();
        break;
    case 20:
        func_0C9EA8();
        break;
    case 13:
        func_0CE738();
        break;
    case 26:
        func_0CE808();
        break;
    case 27:
        func_0CF1D0();
        break;
    case 56:
        func_0D1880();
        break;
    case 34:
        func_0D4C28();
        break;
    case 35:
        func_0CF520();
        break;
    case 38:
        func_0D42A8();
        break;
    case 37:
        func_0D4D80();
        break;
    case 28:
        func_0CEC48();
        break;
    case 29:
        func_0D6F90();
        break;
    case 30:
        func_0D74F8();
        break;
    case 31:
        func_0D8050();
        break;
    case 32:
        func_0D95B8();
        break;
    case 33:
        func_0D9D08();
        break;
    case 14:
        func_0DD240();
        break;
    case 15:
        func_0CFCF8();
        break;
    case 19:
        func_0E1488();
        break;
    case 16:
        func_0CDA30();
        break;
    case 17:
        func_0CB9F0();
        break;
        break;
    }
}
