/* RAC5 role
 * Symbol: func_173228
 * Name: CheckAnimationEnd
 * Kind: inferred
 * Subsystem: Animation
 * Confidence: medium
 * Behavior: Reports completion if no sequence is selected or if the current time is
 *   within 1/25 second of the end or later.
 * Evidence: func_173020 returns the index or -1. func_173168 divides the selected
 *   duration by its table rate before comparison.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x174578
 */
extern int func_173020(unsigned char *o);
extern float func_1731E8(unsigned char *o);
extern float func_173168(unsigned char *o, int n);

int func_173228(unsigned char *a0)
{
    unsigned char *o;
    int s1;
    float f20;
    float f0;

    o = a0;
    s1 = func_173020(o);
    if (s1 == -1) {
        return 1;
    }
    f20 = func_1731E8(o);
    f0 = func_173168(o, s1);
    f20 = f20 + (1.0f / 25.0f);
    return f0 <= f20;
}
