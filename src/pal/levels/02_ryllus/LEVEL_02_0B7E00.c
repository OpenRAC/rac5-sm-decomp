/* RAC5 role
 * Symbol: func_0B7E00
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B7E80 sets D_00211114 and DrawTravelOverlay reads D_0021113C as alpha.
 *   The use of the cleared D_00211144 is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0B8A90
 */
extern unsigned int D_00211114;
extern int D_0021113C;
extern int D_00211144;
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
void func_0B7E00(void)
{
    DecNonzero(&D_00211114);
    D_0021113C = D_00211114 == 0 ? D_0021113C - 6 : D_0021113C + 6;
    LimitMax(&D_0021113C, 255);
    LimitMin(&D_0021113C, 0);
    D_00211144 = 0;
}
