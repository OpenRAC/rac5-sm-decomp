/* RAC5 role
 * Symbol: func_09F3D8
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_09F458 sets D_0019D794 and DrawTravelOverlay reads D_0019D7BC as alpha.
 *   The use of the cleared D_0019D7C4 is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A0018
 */
extern unsigned int D_0019D794;
extern int D_0019D7BC;
extern int D_0019D7C4;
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
void func_09F3D8(void)
{
    DecNonzero(&D_0019D794);
    D_0019D7BC = D_0019D794 == 0 ? D_0019D7BC - 6 : D_0019D7BC + 6;
    LimitMax(&D_0019D7BC, 255);
    LimitMin(&D_0019D7BC, 0);
    D_0019D7C4 = 0;
}
