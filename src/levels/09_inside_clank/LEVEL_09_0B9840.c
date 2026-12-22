/* RAC5 role
 * Symbol: func_0B9840
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the close function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B9840; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B9840 */
extern int D_003101C0;
extern void func_0C8540(void);
extern void func_0C25B0(void);
extern void func_0D1790(void);
extern void func_0BF570(void);
extern void func_0C6E18(void);
extern void func_0BD4A0(void);
extern void func_0BDCE8(void);
extern void func_0CE080(void);
extern void func_0C91D0(void);
extern void func_0D2348(void);
extern void func_0D28F0(void);
extern void func_0D2EC8(void);
extern void func_0D3250(void);
extern void func_0BBA30(void);
extern void func_0BC8D8(void);
extern void func_0C0B08(void);
extern void func_0C0BB0(void);
extern void func_0C1628(void);
extern void func_0C3D88(void);
extern void func_0C6FE0(void);
extern void func_0C1920(void);
extern void func_0C6660(void);
extern void func_0C7110(void);
extern void func_0C10C0(void);
extern void func_0C92B8(void);
extern void func_0C9850(void);
extern void func_0CA530(void);
extern void func_0CBA18(void);
extern void func_0CC070(void);
extern void func_0CFAB0(void);
extern void func_0C21A0(void);
extern void func_0D37A8(void);
extern void func_0C0770(void);
extern void func_0BDD98(void);

void func_0B9840(void)
{
    switch (D_003101C0) {
    case 1:
        func_0C8540();
        break;
    case 2:
        func_0C25B0();
        break;
    case 4:
        func_0D1790();
        break;
    case 5:
        func_0BF570();
        break;
    case 6:
        func_0C6E18();
        break;
    case 7:
        func_0BD4A0();
        break;
    case 8:
        func_0BDCE8();
        break;
    case 9:
    case 18:
        func_0CE080();
        break;
    case 10:
        func_0C91D0();
        break;
    case 11:
        func_0D2348();
        break;
    case 21:
        func_0D28F0();
        break;
    case 22:
        func_0D2EC8();
        break;
    case 24:
        func_0D3250();
        break;
    case 12:
        func_0BBA30();
        break;
    case 20:
        func_0BC8D8();
        break;
    case 13:
        func_0C0B08();
        break;
    case 26:
        func_0C0BB0();
        break;
    case 27:
        func_0C1628();
        break;
    case 56:
        func_0C3D88();
        break;
    case 34:
        func_0C6FE0();
        break;
    case 35:
        func_0C1920();
        break;
    case 38:
        func_0C6660();
        break;
    case 37:
        func_0C7110();
        break;
    case 28:
        func_0C10C0();
        break;
    case 29:
        func_0C92B8();
        break;
    case 30:
        func_0C9850();
        break;
    case 31:
        func_0CA530();
        break;
    case 32:
        func_0CBA18();
        break;
    case 33:
        func_0CC070();
        break;
    case 14:
        func_0CFAB0();
        break;
    case 15:
        func_0C21A0();
        break;
    case 19:
        func_0D37A8();
        break;
    case 16:
        func_0C0770();
        break;
    case 17:
        func_0BDD98();
        break;
        break;
    }
}
