/* RAC5 role
 * Symbol: func_019D00
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_158128 adds to D_00245180 and func_04DBE0 records credits in D_00245184.
 *   The latter also calls func_0B90B0. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x019D58
 */
extern void func_0B90B0(int a);
extern unsigned char D_00245184[];
extern unsigned char D_00245180[];
extern unsigned char D_002082AC[];

void func_019D00(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_00245184;
    a1 = *(unsigned int *)D_00245180;
    if (v1 < a1) {
        p = *(unsigned char **)D_002082AC;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0B90B0(0x4B);
    }
    *(unsigned int *)D_00245184 = 0;
    *(unsigned int *)D_00245180 = 0;
    q = *(unsigned char **)D_002082AC;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
