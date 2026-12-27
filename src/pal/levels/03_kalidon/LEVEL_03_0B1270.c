/* RAC5 role
 * Symbol: func_0B1270
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B12F0 sets D_002147D4 and DrawTravelOverlay reads D_002147FC as alpha.
 *   The use of the cleared D_00214804 is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B1F00
 */
extern unsigned int D_002147D4;
extern int D_002147FC;
extern int D_00214804;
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
void func_0B1270(void)
{
    DecNonzero(&D_002147D4);
    D_002147FC = D_002147D4 == 0 ? D_002147FC - 6 : D_002147FC + 6;
    LimitMax(&D_002147FC, 255);
    LimitMin(&D_002147FC, 0);
    D_00214804 = 0;
}
