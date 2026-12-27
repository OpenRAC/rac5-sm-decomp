/* RAC5 role
 * Symbol: func_0BBE28
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0BBEA8 sets D_00245014 and DrawTravelOverlay reads D_0024503C as alpha.
 *   The use of the cleared D_00245044 is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0BCAB8
 */
extern unsigned int D_00245014;
extern int D_0024503C;
extern int D_00245044;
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
void func_0BBE28(void)
{
    DecNonzero(&D_00245014);
    D_0024503C = D_00245014 == 0 ? D_0024503C - 6 : D_0024503C + 6;
    LimitMax(&D_0024503C, 255);
    LimitMin(&D_0024503C, 0);
    D_00245044 = 0;
}
