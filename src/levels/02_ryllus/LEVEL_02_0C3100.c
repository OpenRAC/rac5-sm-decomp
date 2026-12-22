/* RAC5 role
 * Symbol: func_0C3100
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0DAC88 (ResetWeaponGridView), func_0D26D0
 *   (OpenSelectionGrid), func_0C4E80 (ResetOverlayView), func_0D3A38
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C3100; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C3100 */
extern float D_002119DC;
extern float D_002119E0;
extern char D_0033FF90[];
extern void func_0CBB18(float x, float y);
extern void func_0CBB30(void *setup);
extern void func_0CBC18(void);
extern int D_0033FF40;
extern void func_0CB1E8(void);
extern void func_0DAC88(void);
extern void func_0C8AC0(void);
extern void func_0D03B8(void);
extern void func_0D0968(void);
extern void func_0C6AC8(void);
extern void func_0C7328(void);
extern void func_0D70B8(void);
extern void func_0D26D0(void);
extern void func_0DB3E0(void);
extern void func_0DBAF0(void);
extern void func_0DC588(void);
extern void func_0DC910(void);
extern void func_0C4E80(void);
extern void func_0C5890(void);
extern void func_0CA120(void);
extern void func_0CA1F0(void);
extern void func_0CABB8(void);
extern void func_0CD268(void);
extern void func_0D0610(void);
extern void func_0CAF08(void);
extern void func_0CFC90(void);
extern void func_0D0768(void);
extern void func_0CA630(void);
extern void func_0D2978(void);
extern void func_0D2EE0(void);
extern void func_0D3A38(void);
extern void func_0D4FA0(void);
extern void func_0D56F0(void);
extern void func_0D8C28(void);
extern void func_0CB6E0(void);
extern void func_0DCE60(void);
extern void func_0C9418(void);
extern void func_0C73D8(void);

void func_0C3100(void)
{
    switch (D_0033FF40) {
    case 3:
        func_0CB1E8();
        break;
    case 2:
        func_0CBB18(D_002119DC, D_002119E0);
        func_0CBB30(D_0033FF90);
        func_0CBC18();
        break;
    case 4:
        func_0DAC88();
        break;
    case 5:
        func_0C8AC0();
        break;
    case 6:
        func_0D03B8();
        break;
    case 1:
        func_0D0968();
        break;
    case 7:
        func_0C6AC8();
        break;
    case 8:
        func_0C7328();
        break;
    case 9:
    case 18:
        func_0D70B8();
        break;
    case 10:
        func_0D26D0();
        break;
    case 11:
        func_0DB3E0();
        break;
    case 21:
        func_0DBAF0();
        break;
    case 22:
        func_0DC588();
        break;
    case 24:
        func_0DC910();
        break;
    case 12:
        func_0C4E80();
        break;
    case 20:
        func_0C5890();
        break;
    case 13:
        func_0CA120();
        break;
    case 26:
        func_0CA1F0();
        break;
    case 27:
        func_0CABB8();
        break;
    case 56:
        func_0CD268();
        break;
    case 34:
        func_0D0610();
        break;
    case 35:
        func_0CAF08();
        break;
    case 38:
        func_0CFC90();
        break;
    case 37:
        func_0D0768();
        break;
    case 28:
        func_0CA630();
        break;
    case 29:
        func_0D2978();
        break;
    case 30:
        func_0D2EE0();
        break;
    case 31:
        func_0D3A38();
        break;
    case 32:
        func_0D4FA0();
        break;
    case 33:
        func_0D56F0();
        break;
    case 14:
        func_0D8C28();
        break;
    case 15:
        func_0CB6E0();
        break;
    case 19:
        func_0DCE60();
        break;
    case 16:
        func_0C9418();
        break;
    case 17:
        func_0C73D8();
        break;
        break;
    }
}
