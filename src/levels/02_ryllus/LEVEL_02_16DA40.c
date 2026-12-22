/* RAC5 role
 * Symbol: func_16DA40
 * Name: SpreadAnglesApart
 * Kind: descriptive
 * Subsystem: Vector math / Angles
 * Confidence: high
 * Behavior: Takes up to eight angles and pushes them apart until neighboring
 *   ones differ by the given minimum. The angle with the smallest total
 *   distance to the others becomes the anchor, but the previous anchor is kept
 *   when its total is within 0.5 of the best; the choice is written back. The
 *   others are then sorted by their distance from the anchor and moved pair by
 *   pair, with the table of differences kept up to date.
 * Evidence: Differences are wrapped to the range from minus pi to pi with
 *   fmodf, and the two qsort comparisons func_16E100 and func_16E138 order
 *   records of a float and an index. The two calls in 0x16D3F0 pass minimum
 *   gaps of 30 and 15 degrees in radians and two bytes at 0x10D and 0x10E of
 *   the owner's state.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16DA40; one complete USA placement
 */

/* LEVEL_02.REL:0x16DA40 */
typedef struct {
    float score;
    unsigned int index;
} RankedAngle;

extern float fmodf(float x, float y);
extern float fabsf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_16E100(const void *left, const void *right);
extern int func_16E138(const void *left, const void *right);

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f) {
        angle += 6.2831855f;
    } else if (angle >= 3.1415927f) {
        angle -= 6.2831855f;
    }
    return angle;
}

static __inline__ unsigned char IsNearZero(float x)
{
    if (!(fabsf(x) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

void func_16DA40(float *angles, unsigned int count, unsigned char *preferred, float minGap)
{
    float gaps[8][8];
    RankedAngle ranks[8];
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int n;
    unsigned int m;
    unsigned int first;
    unsigned int second;
    unsigned int anchor;
    float limit;
    float base;
    float gap;
    float shift;

    for (i = 0; i < count; i++) {
        ranks[i].score = 0.0f;
        ranks[i].index = i;
        for (j = 0; j < count; j++) {
            gaps[i][j] = WrapAngle(angles[j] - angles[i]);
            ranks[i].score += fabsf(gaps[i][j]);
        }
    }
    qsort(ranks, count, sizeof(RankedAngle), func_16E100);
    anchor = ranks[0].index;
    if (anchor != *preferred) {
        limit = ranks[0].score + 0.5f;
        for (n = 0; n < count; n++) {
            if (ranks[n].score > limit) {
                break;
            }
            if (ranks[n].index == *preferred) {
                anchor = *preferred;
                break;
            }
        }
    }
    *preferred = anchor;
    base = angles[anchor];
    for (m = 0; m < count; m++) {
        ranks[m].index = m;
        ranks[m].score = WrapAngle(angles[m] - base);
    }
    qsort(ranks, count, sizeof(RankedAngle), func_16E138);
    for (first = 0; first < count; first++) {
        for (second = first + 1; second < count; second++) {
            gap = gaps[ranks[first].index][ranks[second].index];
            if (fabsf(gap) < minGap) {
                if (gap > 0.00001f || (IsNearZero(gap) && ranks[second].score > 0.0f)) {
                    shift = minGap - gap;
                } else {
                    shift = -minGap - gap;
                }
                angles[ranks[second].index] += shift;
                for (k = 0; k < count; k++) {
                    gaps[ranks[second].index][k] -= shift;
                    gaps[k][ranks[second].index] += shift;
                }
            }
        }
    }
}
