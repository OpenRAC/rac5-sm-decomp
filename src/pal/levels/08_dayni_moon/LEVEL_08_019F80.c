/* RAC5 role
 * Symbol: func_019F80
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_167280 adds to D_0027EB00 and func_052718 records credits in D_0027EB04.
 *   The latter also calls func_0C1F40. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x019FD8
 */
extern void func_0C1F40(int a);
extern unsigned char D_0027EB04[];
extern unsigned char D_0027EB00[];
extern unsigned char D_0023CB2C[];

void func_019F80(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_0027EB04;
    a1 = *(unsigned int *)D_0027EB00;
    if (v1 < a1) {
        p = *(unsigned char **)D_0023CB2C;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0C1F40(0x4B);
    }
    *(unsigned int *)D_0027EB04 = 0;
    *(unsigned int *)D_0027EB00 = 0;
    q = *(unsigned char **)D_0023CB2C;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
