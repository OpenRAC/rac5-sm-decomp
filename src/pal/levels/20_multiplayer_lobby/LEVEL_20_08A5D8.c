/* RAC5 role
 * Symbol: func_08A5D8
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_08A658 sets D_0010C874 and DrawTravelOverlay reads D_0010C89C as alpha.
 *   The use of the cleared D_0010C8A4 is unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08B1A8
 */
extern unsigned int D_0010C874;
extern int D_0010C89C;
extern int D_0010C8A4;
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
void func_08A5D8(void)
{
    DecNonzero(&D_0010C874);
    D_0010C89C = D_0010C874 == 0 ? D_0010C89C - 6 : D_0010C89C + 6;
    LimitMax(&D_0010C89C, 255);
    LimitMin(&D_0010C89C, 0);
    D_0010C8A4 = 0;
}
