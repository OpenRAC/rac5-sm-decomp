/* RAC5 role
 * Symbol: func_0B6740
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B67C0 sets D_00215614 and DrawTravelOverlay reads D_0021563C as alpha.
 *   The use of the cleared D_00215644 is unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0B73D0
 */
extern unsigned int D_00215614;
extern int D_0021563C;
extern int D_00215644;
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
void func_0B6740(void)
{
    DecNonzero(&D_00215614);
    D_0021563C = D_00215614 == 0 ? D_0021563C - 6 : D_0021563C + 6;
    LimitMax(&D_0021563C, 255);
    LimitMin(&D_0021563C, 0);
    D_00215644 = 0;
}
