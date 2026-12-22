/* RAC5 role
 * Symbol: func_1E0170
 * Name: ComputeReducedReward
 * Kind: inferred
 * Subsystem: Rewards / Scaling
 * Confidence: medium
 * Behavior: Computes one share of a scaled amount. It multiplies the amount
 *   by a scale, divides it by a number of parts and reduces it by a table
 *   factor chosen from the ratio of an already reached amount to the number of
 *   parts. Returns the result as an integer.
 * Evidence: The table D_00234040 holds the limits 12, 9, 6 and 1 with the
 *   factors 0.05, 0.25, 0.5 and 0.75. An accepted caller multiplies the result
 *   by another value and hands it to a routine for the object. That the amount
 *   is a reward is inferred. A ratio below 1 reads past the table.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E0170; one complete USA placement
 */

/* LEVEL_10.REL:0x1E0170 */
typedef struct {
    float limit;
    float factor;
} RewardStep;

extern RewardStep D_00234040[4];

int func_1E0170(unsigned int reached, int reward, float scale, int parts)
{
    float share;
    float ratio;
    RewardStep *step;
    RewardStep *end;

    share = (float)reward * scale / (float)parts;
    ratio = (float)reached / (float)parts;
    end = D_00234040 + 4;
    for (step = D_00234040; step != end; step++) {
        if (step->limit <= ratio)
            break;
    }
    return (int)(step->factor * share);
}
