/* RAC5 role
 * Symbol: func_195528
 * Name: WrapElapsedTicks
 * Kind: descriptive
 * Subsystem: Timing
 * Confidence: medium
 * Behavior: Returns the elapsed count modulo 52.1 after converting the
 *   timestamp to frames.
 * Evidence: The count is taken from D_0020D138. The reason for the period is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x196958
 */

struct Sub {
    float f00;
};
struct Obj {
    unsigned char pad00[0x54];
    struct Sub *p54;
};
extern int D_0020D138;

float func_195528(struct Obj *o)
{
    float f;
    float m;

    m = 52.1f;
    f = (float)(unsigned int)(D_0020D138 - (int)(o->p54->f00 * 25.0f));
    if (f < 0.0f)
        f = 0.0f;
    return f - m * (float)(int)(f / m);
}
