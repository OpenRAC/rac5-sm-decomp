/* RAC5 role
 * Symbol: func_017E40
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_14B4F8 adds to D_0021C600 and func_049D08 records credits in D_0021C604.
 *   The latter also calls func_0B1920. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x017E98
 */
extern void func_0B1920(int a);
extern unsigned char D_0021C604[];
extern unsigned char D_0021C600[];
extern unsigned char D_001E2EAC[];

void func_017E40(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_0021C604;
    a1 = *(unsigned int *)D_0021C600;
    if (v1 < a1) {
        p = *(unsigned char **)D_001E2EAC;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0B1920(0x4B);
    }
    *(unsigned int *)D_0021C604 = 0;
    *(unsigned int *)D_0021C600 = 0;
    q = *(unsigned char **)D_001E2EAC;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
