/* RAC5 role
 * Symbol: func_1755D8
 * Name: EstimateApproachTime
 * Kind: inferred
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Estimates time from the remaining distance and the closing component of
 *   motion. Returns zero below 0.001 and 1000 for a dot product above -0.0001.
 * Evidence: The normal path divides the distance scaled by 1/25 by the negated dot
 *   product. The two vector sources are unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x176928
 */
float func_1755D8(char *o)
{
    float *v;
    float *w;
    float k;
    float dot;

    k = *(float *)(o + 0xE0);
    if (k < 0.001f) {
        return 0.0f;
    }
    v = (float *)(o + 0x14);
    w = (float *)(o + 0xC0);
    dot = v[0] * w[0] + v[1] * w[1] + v[2] * w[2];
    if (-0.0001f < dot) {
        return 1000.0f;
    }
    return (k * (1.0f / 25.0f)) / -dot;
}
