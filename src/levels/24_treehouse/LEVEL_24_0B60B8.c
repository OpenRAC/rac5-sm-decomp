/* RAC5 role
 * Symbol: func_0B60B8
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the open function of the current menu mode.
 * Evidence: It calls func_0CDC38 (ResetWeaponGridView), func_0C5688
 *   (OpenSelectionGrid), func_0B7E38 (ResetOverlayView), func_0C69F0
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B60B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B60B8 */
extern float D_001CD69C;
extern float D_001CD6A0;
extern char D_002F4950[];
extern void func_0BEAD0(float x, float y);
extern void func_0BEAE8(void *setup);
extern void func_0BEBD0(void);
extern int D_002F4900;
extern void func_0BE1A0(void);
extern void func_0CDC38(void);
extern void func_0BBA78(void);
extern void func_0C3370(void);
extern void func_0C3920(void);
extern void func_0B9A80(void);
extern void func_0BA2E0(void);
extern void func_0CA068(void);
extern void func_0C5688(void);
extern void func_0CE3A0(void);
extern void func_0CEAB0(void);
extern void func_0CF548(void);
extern void func_0CF8D0(void);
extern void func_0B7E38(void);
extern void func_0B8848(void);
extern void func_0BD0D8(void);
extern void func_0BD1A8(void);
extern void func_0BDB70(void);
extern void func_0C0220(void);
extern void func_0C35C8(void);
extern void func_0BDEC0(void);
extern void func_0C2C48(void);
extern void func_0C3720(void);
extern void func_0BD5E8(void);
extern void func_0C5930(void);
extern void func_0C5E98(void);
extern void func_0C69F0(void);
extern void func_0C7F58(void);
extern void func_0C86A8(void);
extern void func_0CBBD8(void);
extern void func_0BE698(void);
extern void func_0CFE20(void);
extern void func_0BC3D0(void);
extern void func_0BA390(void);

void func_0B60B8(void)
{
    switch (D_002F4900) {
    case 3:
        func_0BE1A0();
        break;
    case 2:
        func_0BEAD0(D_001CD69C, D_001CD6A0);
        func_0BEAE8(D_002F4950);
        func_0BEBD0();
        break;
    case 4:
        func_0CDC38();
        break;
    case 5:
        func_0BBA78();
        break;
    case 6:
        func_0C3370();
        break;
    case 1:
        func_0C3920();
        break;
    case 7:
        func_0B9A80();
        break;
    case 8:
        func_0BA2E0();
        break;
    case 9:
    case 18:
        func_0CA068();
        break;
    case 10:
        func_0C5688();
        break;
    case 11:
        func_0CE3A0();
        break;
    case 21:
        func_0CEAB0();
        break;
    case 22:
        func_0CF548();
        break;
    case 24:
        func_0CF8D0();
        break;
    case 12:
        func_0B7E38();
        break;
    case 20:
        func_0B8848();
        break;
    case 13:
        func_0BD0D8();
        break;
    case 26:
        func_0BD1A8();
        break;
    case 27:
        func_0BDB70();
        break;
    case 56:
        func_0C0220();
        break;
    case 34:
        func_0C35C8();
        break;
    case 35:
        func_0BDEC0();
        break;
    case 38:
        func_0C2C48();
        break;
    case 37:
        func_0C3720();
        break;
    case 28:
        func_0BD5E8();
        break;
    case 29:
        func_0C5930();
        break;
    case 30:
        func_0C5E98();
        break;
    case 31:
        func_0C69F0();
        break;
    case 32:
        func_0C7F58();
        break;
    case 33:
        func_0C86A8();
        break;
    case 14:
        func_0CBBD8();
        break;
    case 15:
        func_0BE698();
        break;
    case 19:
        func_0CFE20();
        break;
    case 16:
        func_0BC3D0();
        break;
    case 17:
        func_0BA390();
        break;
        break;
    }
}
