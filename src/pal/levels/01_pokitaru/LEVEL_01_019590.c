/* RAC5 role
 * Symbol: func_019590
 * Name: SettlePendingAwards
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Add any excess of the pending amount over the amount already credited.
 *   Request 75 ticks of display time for a gain, clear both amounts and cap the total at
 *   99,999,999.
 * Evidence: func_154E00 adds to D_0022F880 and func_04D610 records credits in D_0022F884.
 *   The latter also calls func_0B7050. The award unit is uncertain.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0195E8
 */
extern void func_0B7050(int a);
extern unsigned char D_0022F884[];
extern unsigned char D_0022F880[];
extern unsigned char D_001F3FAC[];

void func_019590(void)
{
    unsigned int a1;
    unsigned int v1;
    unsigned char *p;
    unsigned char *q;
    unsigned int cnt;

    v1 = *(unsigned int *)D_0022F884;
    a1 = *(unsigned int *)D_0022F880;
    if (v1 < a1) {
        p = *(unsigned char **)D_001F3FAC;
        cnt = *(unsigned int *)(p + 0x1C68);
        cnt = cnt + (a1 - v1);
        *(unsigned int *)(p + 0x1C68) = cnt;
        func_0B7050(0x4B);
    }
    *(unsigned int *)D_0022F884 = 0;
    *(unsigned int *)D_0022F880 = 0;
    q = *(unsigned char **)D_001F3FAC;
    if (*(unsigned int *)(q + 0x1C68) > 0x05F5E0FF) {
        *(unsigned int *)(q + 0x1C68) = 0x05F5E0FF;
    }
}
