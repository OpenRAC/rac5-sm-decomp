/* RAC5 role
 * Symbol: func_0A8260
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0A82E0 sets D_001CF554 and DrawTravelOverlay reads D_001CF57C as alpha.
 *   The use of the cleared D_001CF584 is unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0A8E80
 */
extern unsigned int D_001CF554;
extern int D_001CF57C;
extern int D_001CF584;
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
void func_0A8260(void)
{
    DecNonzero(&D_001CF554);
    D_001CF57C = D_001CF554 == 0 ? D_001CF57C - 6 : D_001CF57C + 6;
    LimitMax(&D_001CF57C, 255);
    LimitMin(&D_001CF57C, 0);
    D_001CF584 = 0;
}
