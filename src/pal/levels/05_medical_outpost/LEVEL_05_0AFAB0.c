/* RAC5 role
 * Symbol: func_0AFAB0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0AFB30 sets D_001EB4D4 and DrawTravelOverlay reads D_001EB4FC as alpha.
 *   The use of the cleared D_001EB504 is unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B0730
 */
extern unsigned int D_001EB4D4;
extern int D_001EB4FC;
extern int D_001EB504;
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
void func_0AFAB0(void)
{
    DecNonzero(&D_001EB4D4);
    D_001EB4FC = D_001EB4D4 == 0 ? D_001EB4FC - 6 : D_001EB4FC + 6;
    LimitMax(&D_001EB4FC, 255);
    LimitMin(&D_001EB4FC, 0);
    D_001EB504 = 0;
}
