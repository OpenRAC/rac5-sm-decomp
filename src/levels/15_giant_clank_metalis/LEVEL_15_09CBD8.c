/* RAC5 role
 * Symbol: func_09CBD8
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09CBD8, LEVEL_21.REL + 0x09CBD8; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09CBD8 */
extern int D_00240280;
extern void func_0AB8D8(void);
extern void func_0A5948(void);
extern void func_0B4B20(void);
extern void func_0A2908(void);
extern void func_0AA1B0(void);
extern void func_0A0838(void);
extern void func_0A1080(void);
extern void func_0B1410(void);
extern void func_0AC568(void);
extern void func_0B56D8(void);
extern void func_0B5C80(void);
extern void func_0B6258(void);
extern void func_0B65E0(void);
extern void func_09EDC8(void);
extern void func_09FC70(void);
extern void func_0A3EA0(void);
extern void func_0A3F48(void);
extern void func_0A49C0(void);
extern void func_0A7120(void);
extern void func_0AA378(void);
extern void func_0A4CB8(void);
extern void func_0A99F8(void);
extern void func_0AA4A8(void);
extern void func_0A4458(void);
extern void func_0AC650(void);
extern void func_0ACBE8(void);
extern void func_0AD8C8(void);
extern void func_0AEDB0(void);
extern void func_0AF408(void);
extern void func_0B2E40(void);
extern void func_0A5538(void);
extern void func_0B6B38(void);
extern void func_0A3B08(void);
extern void func_0A1130(void);

void func_09CBD8(void)
{
    switch (D_00240280) {
    case 1:
        func_0AB8D8();
        break;
    case 2:
        func_0A5948();
        break;
    case 4:
        func_0B4B20();
        break;
    case 5:
        func_0A2908();
        break;
    case 6:
        func_0AA1B0();
        break;
    case 7:
        func_0A0838();
        break;
    case 8:
        func_0A1080();
        break;
    case 9:
    case 18:
        func_0B1410();
        break;
    case 10:
        func_0AC568();
        break;
    case 11:
        func_0B56D8();
        break;
    case 21:
        func_0B5C80();
        break;
    case 22:
        func_0B6258();
        break;
    case 24:
        func_0B65E0();
        break;
    case 12:
        func_09EDC8();
        break;
    case 20:
        func_09FC70();
        break;
    case 13:
        func_0A3EA0();
        break;
    case 26:
        func_0A3F48();
        break;
    case 27:
        func_0A49C0();
        break;
    case 56:
        func_0A7120();
        break;
    case 34:
        func_0AA378();
        break;
    case 35:
        func_0A4CB8();
        break;
    case 38:
        func_0A99F8();
        break;
    case 37:
        func_0AA4A8();
        break;
    case 28:
        func_0A4458();
        break;
    case 29:
        func_0AC650();
        break;
    case 30:
        func_0ACBE8();
        break;
    case 31:
        func_0AD8C8();
        break;
    case 32:
        func_0AEDB0();
        break;
    case 33:
        func_0AF408();
        break;
    case 14:
        func_0B2E40();
        break;
    case 15:
        func_0A5538();
        break;
    case 19:
        func_0B6B38();
        break;
    case 16:
        func_0A3B08();
        break;
    case 17:
        func_0A1130();
        break;
        break;
    }
}
