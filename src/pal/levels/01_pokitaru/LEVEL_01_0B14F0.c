/* RAC5 role
 * Symbol: func_0B14F0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_0B1570 sets D_001FC154 and DrawTravelOverlay reads D_001FC17C as alpha.
 *   The use of the cleared D_001FC184 is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B2180
 */
extern unsigned int D_001FC154;
extern int D_001FC17C;
extern int D_001FC184;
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
void func_0B14F0(void)
{
    DecNonzero(&D_001FC154);
    D_001FC17C = D_001FC154 == 0 ? D_001FC17C - 6 : D_001FC17C + 6;
    LimitMax(&D_001FC17C, 255);
    LimitMin(&D_001FC17C, 0);
    D_001FC184 = 0;
}
