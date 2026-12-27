/* RAC5 role
 * Symbol: func_09EEF0
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_09EF70 sets D_001AB614 and DrawTravelOverlay reads D_001AB63C as alpha.
 *   The use of the cleared D_001AB644 is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x09FB30
 */
extern unsigned int D_001AB614;
extern int D_001AB63C;
extern int D_001AB644;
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
void func_09EEF0(void)
{
    DecNonzero(&D_001AB614);
    D_001AB63C = D_001AB614 == 0 ? D_001AB63C - 6 : D_001AB63C + 6;
    LimitMax(&D_001AB63C, 255);
    LimitMin(&D_001AB63C, 0);
    D_001AB644 = 0;
}
