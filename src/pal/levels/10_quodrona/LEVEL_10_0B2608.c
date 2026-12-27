/* RAC5 role
 * Symbol: func_0B2608
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B2688 sets D_00205154 and DrawTravelOverlay reads D_0020517C as alpha.
 *   The use of the cleared D_00205184 is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B3298
 */
extern unsigned int D_00205154;
extern int D_0020517C;
extern int D_00205184;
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
void func_0B2608(void)
{
    DecNonzero(&D_00205154);
    D_0020517C = D_00205154 == 0 ? D_0020517C - 6 : D_0020517C + 6;
    LimitMax(&D_0020517C, 255);
    LimitMin(&D_0020517C, 0);
    D_00205184 = 0;
}
