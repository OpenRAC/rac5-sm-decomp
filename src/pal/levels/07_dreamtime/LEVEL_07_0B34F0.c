/* RAC5 role
 * Symbol: func_0B34F0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B3570 sets D_00210454 and DrawTravelOverlay reads D_0021047C as alpha.
 *   The use of the cleared D_00210484 is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B4180
 */
extern unsigned int D_00210454;
extern int D_0021047C;
extern int D_00210484;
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
void func_0B34F0(void)
{
    DecNonzero(&D_00210454);
    D_0021047C = D_00210454 == 0 ? D_0021047C - 6 : D_0021047C + 6;
    LimitMax(&D_0021047C, 255);
    LimitMin(&D_0021047C, 0);
    D_00210484 = 0;
}
