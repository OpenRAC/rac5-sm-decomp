/* RAC5 role
 * Symbol: func_09F770
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_09F7F0 sets D_001AB314 and DrawTravelOverlay reads D_001AB33C as alpha.
 *   The use of the cleared D_001AB344 is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A03B0
 */
extern unsigned int D_001AB314;
extern int D_001AB33C;
extern int D_001AB344;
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
void func_09F770(void)
{
    DecNonzero(&D_001AB314);
    D_001AB33C = D_001AB314 == 0 ? D_001AB33C - 6 : D_001AB33C + 6;
    LimitMax(&D_001AB33C, 255);
    LimitMin(&D_001AB33C, 0);
    D_001AB344 = 0;
}
