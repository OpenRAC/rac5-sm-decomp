/* RAC5 role
 * Symbol: func_0ABCC0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0ABD40 sets D_001EB054 and DrawTravelOverlay reads D_001EB07C as alpha.
 *   The use of the cleared D_001EB084 is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0AC940
 */
extern unsigned int D_001EB054;
extern int D_001EB07C;
extern int D_001EB084;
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
void func_0ABCC0(void)
{
    DecNonzero(&D_001EB054);
    D_001EB07C = D_001EB054 == 0 ? D_001EB07C - 6 : D_001EB07C + 6;
    LimitMax(&D_001EB07C, 255);
    LimitMin(&D_001EB07C, 0);
    D_001EB084 = 0;
}
