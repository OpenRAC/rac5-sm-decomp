/* RAC5 role
 * Symbol: func_0BC590
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BC590; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BC590 */
extern int D_00328A40;
extern void func_0CB290(void);
extern void func_0C5300(void);
extern void func_0D44E0(void);
extern void func_0C22C0(void);
extern void func_0C9B68(void);
extern void func_0C01F0(void);
extern void func_0C0A38(void);
extern void func_0D0DD0(void);
extern void func_0CBF20(void);
extern void func_0D5098(void);
extern void func_0D5640(void);
extern void func_0D5C18(void);
extern void func_0D5FA0(void);
extern void func_0BE780(void);
extern void func_0BF628(void);
extern void func_0C3858(void);
extern void func_0C3900(void);
extern void func_0C4378(void);
extern void func_0C6AD8(void);
extern void func_0C9D30(void);
extern void func_0C4670(void);
extern void func_0C93B0(void);
extern void func_0C9E60(void);
extern void func_0C3E10(void);
extern void func_0CC008(void);
extern void func_0CC5A0(void);
extern void func_0CD280(void);
extern void func_0CE768(void);
extern void func_0CEDC0(void);
extern void func_0D2800(void);
extern void func_0C4EF0(void);
extern void func_0D64F8(void);
extern void func_0C34C0(void);
extern void func_0C0AE8(void);

void func_0BC590(void)
{
    switch (D_00328A40) {
    case 1:
        func_0CB290();
        break;
    case 2:
        func_0C5300();
        break;
    case 4:
        func_0D44E0();
        break;
    case 5:
        func_0C22C0();
        break;
    case 6:
        func_0C9B68();
        break;
    case 7:
        func_0C01F0();
        break;
    case 8:
        func_0C0A38();
        break;
    case 9:
    case 18:
        func_0D0DD0();
        break;
    case 10:
        func_0CBF20();
        break;
    case 11:
        func_0D5098();
        break;
    case 21:
        func_0D5640();
        break;
    case 22:
        func_0D5C18();
        break;
    case 24:
        func_0D5FA0();
        break;
    case 12:
        func_0BE780();
        break;
    case 20:
        func_0BF628();
        break;
    case 13:
        func_0C3858();
        break;
    case 26:
        func_0C3900();
        break;
    case 27:
        func_0C4378();
        break;
    case 56:
        func_0C6AD8();
        break;
    case 34:
        func_0C9D30();
        break;
    case 35:
        func_0C4670();
        break;
    case 38:
        func_0C93B0();
        break;
    case 37:
        func_0C9E60();
        break;
    case 28:
        func_0C3E10();
        break;
    case 29:
        func_0CC008();
        break;
    case 30:
        func_0CC5A0();
        break;
    case 31:
        func_0CD280();
        break;
    case 32:
        func_0CE768();
        break;
    case 33:
        func_0CEDC0();
        break;
    case 14:
        func_0D2800();
        break;
    case 15:
        func_0C4EF0();
        break;
    case 19:
        func_0D64F8();
        break;
    case 16:
        func_0C34C0();
        break;
    case 17:
        func_0C0AE8();
        break;
        break;
    }
}
