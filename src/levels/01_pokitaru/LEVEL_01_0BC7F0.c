/* RAC5 role
 * Symbol: func_0BC7F0
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D42F8 (ResetWeaponGridView), func_0CBD40
 *   (OpenSelectionGrid), func_0BE570 (ResetOverlayView), func_0CD0A8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BC7F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BC7F0 */
extern float D_001FCA1C;
extern float D_001FCA20;
extern char D_00328A90[];
extern void func_0C5208(float x, float y);
extern void func_0C5220(void *setup);
extern void func_0C5308(void);
extern int D_00328A40;
extern void func_0C48D8(void);
extern void func_0D42F8(void);
extern void func_0C21B0(void);
extern void func_0C9AA8(void);
extern void func_0CA058(void);
extern void func_0C01B8(void);
extern void func_0C0A18(void);
extern void func_0D0728(void);
extern void func_0CBD40(void);
extern void func_0D4A50(void);
extern void func_0D5160(void);
extern void func_0D5BF8(void);
extern void func_0D5F80(void);
extern void func_0BE570(void);
extern void func_0BEF80(void);
extern void func_0C3810(void);
extern void func_0C38E0(void);
extern void func_0C42A8(void);
extern void func_0C6958(void);
extern void func_0C9D00(void);
extern void func_0C45F8(void);
extern void func_0C9380(void);
extern void func_0C9E58(void);
extern void func_0C3D20(void);
extern void func_0CBFE8(void);
extern void func_0CC550(void);
extern void func_0CD0A8(void);
extern void func_0CE610(void);
extern void func_0CED60(void);
extern void func_0D2298(void);
extern void func_0C4DD0(void);
extern void func_0D64D0(void);
extern void func_0C2B08(void);
extern void func_0C0AC8(void);

void func_0BC7F0(void)
{
    switch (D_00328A40) {
    case 3:
        func_0C48D8();
        break;
    case 2:
        func_0C5208(D_001FCA1C, D_001FCA20);
        func_0C5220(D_00328A90);
        func_0C5308();
        break;
    case 4:
        func_0D42F8();
        break;
    case 5:
        func_0C21B0();
        break;
    case 6:
        func_0C9AA8();
        break;
    case 1:
        func_0CA058();
        break;
    case 7:
        func_0C01B8();
        break;
    case 8:
        func_0C0A18();
        break;
    case 9:
    case 18:
        func_0D0728();
        break;
    case 10:
        func_0CBD40();
        break;
    case 11:
        func_0D4A50();
        break;
    case 21:
        func_0D5160();
        break;
    case 22:
        func_0D5BF8();
        break;
    case 24:
        func_0D5F80();
        break;
    case 12:
        func_0BE570();
        break;
    case 20:
        func_0BEF80();
        break;
    case 13:
        func_0C3810();
        break;
    case 26:
        func_0C38E0();
        break;
    case 27:
        func_0C42A8();
        break;
    case 56:
        func_0C6958();
        break;
    case 34:
        func_0C9D00();
        break;
    case 35:
        func_0C45F8();
        break;
    case 38:
        func_0C9380();
        break;
    case 37:
        func_0C9E58();
        break;
    case 28:
        func_0C3D20();
        break;
    case 29:
        func_0CBFE8();
        break;
    case 30:
        func_0CC550();
        break;
    case 31:
        func_0CD0A8();
        break;
    case 32:
        func_0CE610();
        break;
    case 33:
        func_0CED60();
        break;
    case 14:
        func_0D2298();
        break;
    case 15:
        func_0C4DD0();
        break;
    case 19:
        func_0D64D0();
        break;
    case 16:
        func_0C2B08();
        break;
    case 17:
        func_0C0AC8();
        break;
        break;
    }
}
