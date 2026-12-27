/* RAC5 role
 * Symbol: func_0AAD68
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0AADE8 sets D_001CCDD4 and DrawTravelOverlay reads D_001CCDFC as alpha.
 *   The use of the cleared D_001CCE04 is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AB998
 */
extern unsigned int D_001CCDD4;
extern int D_001CCDFC;
extern int D_001CCE04;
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
void func_0AAD68(void)
{
    DecNonzero(&D_001CCDD4);
    D_001CCDFC = D_001CCDD4 == 0 ? D_001CCDFC - 6 : D_001CCDFC + 6;
    LimitMax(&D_001CCDFC, 255);
    LimitMin(&D_001CCDFC, 0);
    D_001CCE04 = 0;
}
