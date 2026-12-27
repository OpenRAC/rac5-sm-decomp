/* RAC5 role
 * Symbol: func_09FB00
 * Name: FadeTravelOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down the display timer and raise opacity by six while time remains or
 *   lower it by six afterward. Clamp to 0 through 255 and clear the frame flag.
 * Evidence: func_09FB80 sets D_0015B4D4 and DrawTravelOverlay reads D_0015B4FC as alpha.
 *   The use of the cleared D_0015B504 is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A0720
 */
extern unsigned int D_0015B4D4;
extern int D_0015B4FC;
extern int D_0015B504;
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
void func_09FB00(void)
{
    DecNonzero(&D_0015B4D4);
    D_0015B4FC = D_0015B4D4 == 0 ? D_0015B4FC - 6 : D_0015B4FC + 6;
    LimitMax(&D_0015B4FC, 255);
    LimitMin(&D_0015B4FC, 0);
    D_0015B504 = 0;
}
