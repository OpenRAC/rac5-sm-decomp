/* RAC5 role
 * Symbol: func_09CE38
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0B4938 (ResetWeaponGridView), func_0AC388
 *   (OpenSelectionGrid), func_09EBB8 (ResetOverlayView), func_0AD6F0
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09CE38, LEVEL_21.REL + 0x09CE38; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09CE38 */
extern float D_0015169C;
extern float D_001516A0;
extern char D_002402D0[];
extern void func_0A5850(float x, float y);
extern void func_0A5868(void *setup);
extern void func_0A5950(void);
extern int D_00240280;
extern void func_0A4F20(void);
extern void func_0B4938(void);
extern void func_0A27F8(void);
extern void func_0AA0F0(void);
extern void func_0AA6A0(void);
extern void func_0A0800(void);
extern void func_0A1060(void);
extern void func_0B0D68(void);
extern void func_0AC388(void);
extern void func_0B5090(void);
extern void func_0B57A0(void);
extern void func_0B6238(void);
extern void func_0B65C0(void);
extern void func_09EBB8(void);
extern void func_09F5C8(void);
extern void func_0A3E58(void);
extern void func_0A3F28(void);
extern void func_0A48F0(void);
extern void func_0A6FA0(void);
extern void func_0AA348(void);
extern void func_0A4C40(void);
extern void func_0A99C8(void);
extern void func_0AA4A0(void);
extern void func_0A4368(void);
extern void func_0AC630(void);
extern void func_0ACB98(void);
extern void func_0AD6F0(void);
extern void func_0AEC58(void);
extern void func_0AF3A8(void);
extern void func_0B28D8(void);
extern void func_0A5418(void);
extern void func_0B6B10(void);
extern void func_0A3150(void);
extern void func_0A1110(void);

void func_09CE38(void)
{
    switch (D_00240280) {
    case 3:
        func_0A4F20();
        break;
    case 2:
        func_0A5850(D_0015169C, D_001516A0);
        func_0A5868(D_002402D0);
        func_0A5950();
        break;
    case 4:
        func_0B4938();
        break;
    case 5:
        func_0A27F8();
        break;
    case 6:
        func_0AA0F0();
        break;
    case 1:
        func_0AA6A0();
        break;
    case 7:
        func_0A0800();
        break;
    case 8:
        func_0A1060();
        break;
    case 9:
    case 18:
        func_0B0D68();
        break;
    case 10:
        func_0AC388();
        break;
    case 11:
        func_0B5090();
        break;
    case 21:
        func_0B57A0();
        break;
    case 22:
        func_0B6238();
        break;
    case 24:
        func_0B65C0();
        break;
    case 12:
        func_09EBB8();
        break;
    case 20:
        func_09F5C8();
        break;
    case 13:
        func_0A3E58();
        break;
    case 26:
        func_0A3F28();
        break;
    case 27:
        func_0A48F0();
        break;
    case 56:
        func_0A6FA0();
        break;
    case 34:
        func_0AA348();
        break;
    case 35:
        func_0A4C40();
        break;
    case 38:
        func_0A99C8();
        break;
    case 37:
        func_0AA4A0();
        break;
    case 28:
        func_0A4368();
        break;
    case 29:
        func_0AC630();
        break;
    case 30:
        func_0ACB98();
        break;
    case 31:
        func_0AD6F0();
        break;
    case 32:
        func_0AEC58();
        break;
    case 33:
        func_0AF3A8();
        break;
    case 14:
        func_0B28D8();
        break;
    case 15:
        func_0A5418();
        break;
    case 19:
        func_0B6B10();
        break;
    case 16:
        func_0A3150();
        break;
    case 17:
        func_0A1110();
        break;
        break;
    }
}
