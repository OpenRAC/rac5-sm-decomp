/* RAC5 role
 * Symbol: func_018A00
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_14DDE0 adds to D_00217000 and func_049AF0 records credits in D_00217004.
 *   The latter also calls func_0B4300. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x018A58
 */
extern void func_0B4300(int a);
extern unsigned char D_00217004[];
extern unsigned char D_00217000[];
extern unsigned char D_001DDDAC[];

void func_018A00(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_00217004;
    a1 = *(unsigned int *)D_00217000;
    if (v1 < a1) {
        p = *(unsigned char **)D_001DDDAC;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0B4300(0x4B);
    }
    *(unsigned int *)D_00217004 = 0;
    *(unsigned int *)D_00217000 = 0;
    q = *(unsigned char **)D_001DDDAC;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
