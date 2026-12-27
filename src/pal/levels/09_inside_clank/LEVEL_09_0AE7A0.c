/* RAC5 role
 * Symbol: func_0AE7A0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0AE820 sets D_001E5F54 and DrawTravelOverlay reads D_001E5F7C as alpha.
 *   The use of the cleared D_001E5F84 is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0AF430
 */
extern unsigned int D_001E5F54;
extern int D_001E5F7C;
extern int D_001E5F84;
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
void func_0AE7A0(void)
{
    DecNonzero(&D_001E5F54);
    D_001E5F7C = D_001E5F54 == 0 ? D_001E5F7C - 6 : D_001E5F7C + 6;
    LimitMax(&D_001E5F7C, 255);
    LimitMin(&D_001E5F7C, 0);
    D_001E5F84 = 0;
}
