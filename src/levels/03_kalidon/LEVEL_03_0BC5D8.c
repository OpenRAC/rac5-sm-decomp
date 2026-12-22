/* RAC5 role
 * Symbol: func_0BC5D8
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D40E0 (ResetWeaponGridView), func_0CBB28
 *   (OpenSelectionGrid), func_0BE358 (ResetOverlayView), func_0CCE90
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BC5D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BC5D8 */
extern float D_0021509C;
extern float D_002150A0;
extern char D_00343910[];
extern void func_0C4FF0(float x, float y);
extern void func_0C5008(void *setup);
extern void func_0C50F0(void);
extern int D_003438C0;
extern void func_0C46C0(void);
extern void func_0D40E0(void);
extern void func_0C1F98(void);
extern void func_0C9890(void);
extern void func_0C9E40(void);
extern void func_0BFFA0(void);
extern void func_0C0800(void);
extern void func_0D0510(void);
extern void func_0CBB28(void);
extern void func_0D4838(void);
extern void func_0D4F48(void);
extern void func_0D59E0(void);
extern void func_0D5D68(void);
extern void func_0BE358(void);
extern void func_0BED68(void);
extern void func_0C35F8(void);
extern void func_0C36C8(void);
extern void func_0C4090(void);
extern void func_0C6740(void);
extern void func_0C9AE8(void);
extern void func_0C43E0(void);
extern void func_0C9168(void);
extern void func_0C9C40(void);
extern void func_0C3B08(void);
extern void func_0CBDD0(void);
extern void func_0CC338(void);
extern void func_0CCE90(void);
extern void func_0CE3F8(void);
extern void func_0CEB48(void);
extern void func_0D2080(void);
extern void func_0C4BB8(void);
extern void func_0D62B8(void);
extern void func_0C28F0(void);
extern void func_0C08B0(void);

void func_0BC5D8(void)
{
    switch (D_003438C0) {
    case 3:
        func_0C46C0();
        break;
    case 2:
        func_0C4FF0(D_0021509C, D_002150A0);
        func_0C5008(D_00343910);
        func_0C50F0();
        break;
    case 4:
        func_0D40E0();
        break;
    case 5:
        func_0C1F98();
        break;
    case 6:
        func_0C9890();
        break;
    case 1:
        func_0C9E40();
        break;
    case 7:
        func_0BFFA0();
        break;
    case 8:
        func_0C0800();
        break;
    case 9:
    case 18:
        func_0D0510();
        break;
    case 10:
        func_0CBB28();
        break;
    case 11:
        func_0D4838();
        break;
    case 21:
        func_0D4F48();
        break;
    case 22:
        func_0D59E0();
        break;
    case 24:
        func_0D5D68();
        break;
    case 12:
        func_0BE358();
        break;
    case 20:
        func_0BED68();
        break;
    case 13:
        func_0C35F8();
        break;
    case 26:
        func_0C36C8();
        break;
    case 27:
        func_0C4090();
        break;
    case 56:
        func_0C6740();
        break;
    case 34:
        func_0C9AE8();
        break;
    case 35:
        func_0C43E0();
        break;
    case 38:
        func_0C9168();
        break;
    case 37:
        func_0C9C40();
        break;
    case 28:
        func_0C3B08();
        break;
    case 29:
        func_0CBDD0();
        break;
    case 30:
        func_0CC338();
        break;
    case 31:
        func_0CCE90();
        break;
    case 32:
        func_0CE3F8();
        break;
    case 33:
        func_0CEB48();
        break;
    case 14:
        func_0D2080();
        break;
    case 15:
        func_0C4BB8();
        break;
    case 19:
        func_0D62B8();
        break;
    case 16:
        func_0C28F0();
        break;
    case 17:
        func_0C08B0();
        break;
        break;
    }
}
