/* RAC5 role
 * Symbol: func_09FEE0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_09FF60 sets D_001AA194 and DrawTravelOverlay reads D_001AA1BC as alpha.
 *   The use of the cleared D_001AA1C4 is unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A0B20
 */
extern unsigned int D_001AA194;
extern int D_001AA1BC;
extern int D_001AA1C4;
static __inline__ void DecNonzero(unsigned int *value)
{
    if (*value != 0) --*value;
}
static __inline__ void LimitMax(int *value, int limit)
{
    if (*value > limit) *value = limit;
}
static __inline__ void LimitMin(int *value, int limit)
{
    if (*value < limit) *value = limit;
}
void func_09FEE0(void)
{
    DecNonzero(&D_001AA194);
    D_001AA1BC = D_001AA194 == 0 ? D_001AA1BC - 6 : D_001AA1BC + 6;
    LimitMax(&D_001AA1BC, 255);
    LimitMin(&D_001AA1BC, 0);
    D_001AA1C4 = 0;
}
