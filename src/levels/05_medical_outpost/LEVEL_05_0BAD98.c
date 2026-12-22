/* RAC5 role
 * Symbol: func_0BAD98
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0D28A0 (ResetWeaponGridView), func_0CA2E8
 *   (OpenSelectionGrid), func_0BCB18 (ResetOverlayView), func_0CB650
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BAD98; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BAD98 */
extern float D_001EBD9C;
extern float D_001EBDA0;
extern char D_00314950[];
extern void func_0C37B0(float x, float y);
extern void func_0C37C8(void *setup);
extern void func_0C38B0(void);
extern int D_00314900;
extern void func_0C2E80(void);
extern void func_0D28A0(void);
extern void func_0C0758(void);
extern void func_0C8050(void);
extern void func_0C8600(void);
extern void func_0BE760(void);
extern void func_0BEFC0(void);
extern void func_0CECD0(void);
extern void func_0CA2E8(void);
extern void func_0D2FF8(void);
extern void func_0D3708(void);
extern void func_0D41A0(void);
extern void func_0D4528(void);
extern void func_0BCB18(void);
extern void func_0BD528(void);
extern void func_0C1DB8(void);
extern void func_0C1E88(void);
extern void func_0C2850(void);
extern void func_0C4F00(void);
extern void func_0C82A8(void);
extern void func_0C2BA0(void);
extern void func_0C7928(void);
extern void func_0C8400(void);
extern void func_0C22C8(void);
extern void func_0CA590(void);
extern void func_0CAAF8(void);
extern void func_0CB650(void);
extern void func_0CCBB8(void);
extern void func_0CD308(void);
extern void func_0D0840(void);
extern void func_0C3378(void);
extern void func_0D4A78(void);
extern void func_0C10B0(void);
extern void func_0BF070(void);

void func_0BAD98(void)
{
    switch (D_00314900) {
    case 3:
        func_0C2E80();
        break;
    case 2:
        func_0C37B0(D_001EBD9C, D_001EBDA0);
        func_0C37C8(D_00314950);
        func_0C38B0();
        break;
    case 4:
        func_0D28A0();
        break;
    case 5:
        func_0C0758();
        break;
    case 6:
        func_0C8050();
        break;
    case 1:
        func_0C8600();
        break;
    case 7:
        func_0BE760();
        break;
    case 8:
        func_0BEFC0();
        break;
    case 9:
    case 18:
        func_0CECD0();
        break;
    case 10:
        func_0CA2E8();
        break;
    case 11:
        func_0D2FF8();
        break;
    case 21:
        func_0D3708();
        break;
    case 22:
        func_0D41A0();
        break;
    case 24:
        func_0D4528();
        break;
    case 12:
        func_0BCB18();
        break;
    case 20:
        func_0BD528();
        break;
    case 13:
        func_0C1DB8();
        break;
    case 26:
        func_0C1E88();
        break;
    case 27:
        func_0C2850();
        break;
    case 56:
        func_0C4F00();
        break;
    case 34:
        func_0C82A8();
        break;
    case 35:
        func_0C2BA0();
        break;
    case 38:
        func_0C7928();
        break;
    case 37:
        func_0C8400();
        break;
    case 28:
        func_0C22C8();
        break;
    case 29:
        func_0CA590();
        break;
    case 30:
        func_0CAAF8();
        break;
    case 31:
        func_0CB650();
        break;
    case 32:
        func_0CCBB8();
        break;
    case 33:
        func_0CD308();
        break;
    case 14:
        func_0D0840();
        break;
    case 15:
        func_0C3378();
        break;
    case 19:
        func_0D4A78();
        break;
    case 16:
        func_0C10B0();
        break;
    case 17:
        func_0BF070();
        break;
        break;
    }
}
