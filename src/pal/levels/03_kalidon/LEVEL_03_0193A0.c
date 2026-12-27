/* RAC5 role
 * Symbol: func_0193A0
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_154290 adds to D_0024A700 and func_04B870 records credits in D_0024A704.
 *   The latter also calls func_0B6E38. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0193F8
 */
extern void func_0B6E38(int a);
extern unsigned char D_0024A704[];
extern unsigned char D_0024A700[];
extern unsigned char D_0020C62C[];

void func_0193A0(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_0024A704;
    a1 = *(unsigned int *)D_0024A700;
    if (v1 < a1) {
        p = *(unsigned char **)D_0020C62C;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0B6E38(0x4B);
    }
    *(unsigned int *)D_0024A704 = 0;
    *(unsigned int *)D_0024A700 = 0;
    q = *(unsigned char **)D_0020C62C;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
