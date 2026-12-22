/* RAC5 role
 * Symbol: func_1368F8
 * Name: StepLimitedMotion3
 * Kind: descriptive
 * Subsystem: Movement / Axis step
 * Confidence: high
 * Behavior: Advances a three-component position by one limited step per
 *   component. Each component has its own velocity, acceleration,
 *   deceleration, speed limit and range, and the new position and velocity are
 *   written to two output vectors.
 * Evidence: The body is a loop of three calls to func_1366D8, the one-axis
 *   step, with the same component of all nine vectors.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1368F8, LEVEL_21.REL + 0x1368F8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1368F8 */
extern void func_1366D8(float *value, float *change, float base, float delta,
                        float threshold, float width, float limit, float low, float high);

void func_1368F8(float *value, float *change, const float *base, const float *delta,
                 const float *threshold, const float *width, const float *limit,
                 const float *low, const float *high)
{
    int i;

    for (i = 0; i < 3; i++)
        func_1366D8(&value[i], &change[i], base[i], delta[i], threshold[i], width[i], limit[i], low[i], high[i]);
}
