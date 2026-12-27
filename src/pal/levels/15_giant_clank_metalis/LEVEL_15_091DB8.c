/* RAC5 role
 * Symbol: func_091DB8
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_091E38 sets D_00150DD4 and DrawTravelOverlay reads D_00150DFC as alpha.
 *   The use of the cleared D_00150E04 is unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0929B0
 */
extern unsigned int D_00150DD4;
extern int D_00150DFC;
extern int D_00150E04;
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
void func_091DB8(void)
{
    DecNonzero(&D_00150DD4);
    D_00150DFC = D_00150DD4 == 0 ? D_00150DFC - 6 : D_00150DFC + 6;
    LimitMax(&D_00150DFC, 255);
    LimitMin(&D_00150DFC, 0);
    D_00150E04 = 0;
}
