/* RAC5 role
 * Symbol: func_0AACA0
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0C2838 (ResetWeaponGridView), func_0BA288
 *   (OpenSelectionGrid), func_0ACA20 (ResetOverlayView), func_0BB5F0
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AACA0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AACA0 */
extern float D_0015BD9C;
extern float D_0015BDA0;
extern char D_0027E650[];
extern void func_0B36B8(float x, float y);
extern void func_0B36D0(void *setup);
extern void func_0B37B8(void);
extern int D_0027E600;
extern void func_0B2D88(void);
extern void func_0C2838(void);
extern void func_0B0660(void);
extern void func_0B7F58(void);
extern void func_0B85A0(void);
extern void func_0AE668(void);
extern void func_0AEEC8(void);
extern void func_0BEC68(void);
extern void func_0BA288(void);
extern void func_0C2F90(void);
extern void func_0C36A0(void);
extern void func_0C4138(void);
extern void func_0C44C0(void);
extern void func_0ACA20(void);
extern void func_0AD430(void);
extern void func_0B1CC0(void);
extern void func_0B1D90(void);
extern void func_0B2758(void);
extern void func_0B4E08(void);
extern void func_0B81B0(void);
extern void func_0B2AA8(void);
extern void func_0B7830(void);
extern void func_0B8390(void);
extern void func_0B21D0(void);
extern void func_0BA530(void);
extern void func_0BAA98(void);
extern void func_0BB5F0(void);
extern void func_0BCB58(void);
extern void func_0BD2A8(void);
extern void func_0C07D8(void);
extern void func_0B3280(void);
extern void func_0C4A10(void);
extern void func_0B0FB8(void);
extern void func_0AEF78(void);

void func_0AACA0(void)
{
    switch (D_0027E600) {
    case 3:
        func_0B2D88();
        break;
    case 2:
        func_0B36B8(D_0015BD9C, D_0015BDA0);
        func_0B36D0(D_0027E650);
        func_0B37B8();
        break;
    case 4:
        func_0C2838();
        break;
    case 5:
        func_0B0660();
        break;
    case 6:
        func_0B7F58();
        break;
    case 1:
        func_0B85A0();
        break;
    case 7:
        func_0AE668();
        break;
    case 8:
        func_0AEEC8();
        break;
    case 9:
    case 18:
        func_0BEC68();
        break;
    case 10:
        func_0BA288();
        break;
    case 11:
        func_0C2F90();
        break;
    case 21:
        func_0C36A0();
        break;
    case 22:
        func_0C4138();
        break;
    case 24:
        func_0C44C0();
        break;
    case 12:
        func_0ACA20();
        break;
    case 20:
        func_0AD430();
        break;
    case 13:
        func_0B1CC0();
        break;
    case 26:
        func_0B1D90();
        break;
    case 27:
        func_0B2758();
        break;
    case 56:
        func_0B4E08();
        break;
    case 34:
        func_0B81B0();
        break;
    case 35:
        func_0B2AA8();
        break;
    case 38:
        func_0B7830();
        break;
    case 37:
        func_0B8390();
        break;
    case 28:
        func_0B21D0();
        break;
    case 29:
        func_0BA530();
        break;
    case 30:
        func_0BAA98();
        break;
    case 31:
        func_0BB5F0();
        break;
    case 32:
        func_0BCB58();
        break;
    case 33:
        func_0BD2A8();
        break;
    case 14:
        func_0C07D8();
        break;
    case 15:
        func_0B3280();
        break;
    case 19:
        func_0C4A10();
        break;
    case 16:
        func_0B0FB8();
        break;
    case 17:
        func_0AEF78();
        break;
        break;
    }
}
