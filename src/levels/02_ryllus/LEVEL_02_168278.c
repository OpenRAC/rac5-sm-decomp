/* RAC5 role
 * Symbol: func_168278
 * Name: SpreadHeadings
 * Kind: descriptive
 * Subsystem: Enemies / Group movement
 * Confidence: medium
 * Behavior: Spreads up to eight headings. It fills the table of wrapped
 *   pairwise differences and sums their sizes, sorts the entries by that sum
 *   and takes the most central one, keeping the entry whose id was used last
 *   time when its sum is within 0.5 of the best. The chosen id is stored. The
 *   headings are then sorted by their offset from the chosen one, and every
 *   pair closer than the wanted gap is widened by moving the second heading,
 *   with the table kept up to date.
 * Evidence: fmodf with 6.2831855 and the tests against 3.1415927 wrap each
 *   difference, and qsort is called with the comparison functions func_168950
 *   and func_168988. The parameter with the ids is only compared with the
 *   stored one. What the headings belong to is not visible here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x168278; one complete USA placement
 */

/* LEVEL_02.REL:0x168278 */
typedef struct Rank {
    float score;
    unsigned int index;
} Rank;

extern float fmodf(float x, float y);
extern float fabsf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_168950(const void *a, const void *b);
extern int func_168988(const void *a, const void *b);

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        return angle + 6.2831855f;
    if (angle >= 3.1415927f)
        return angle - 6.2831855f;
    return angle;
}

static __inline__ int IsZero(float x, float tolerance)
{
    return fabsf(x) <= tolerance;
}

void func_168278(float *angles, const int *ids, unsigned int count, int *preferred, float gap)
{
    float differences[8][8];
    Rank ranks[8];
    unsigned int i;
    unsigned int j;
    unsigned int n;
    unsigned int m;
    unsigned int first;
    unsigned int second;
    unsigned int k;
    unsigned int best;
    int id;
    float limit;
    float base;
    float difference;
    float shift;

    for (i = 0; i < count; i++) {
        ranks[i].score = 0.0f;
        ranks[i].index = i;
        for (j = 0; j < count; j++) {
            differences[i][j] = WrapAngle(angles[j] - angles[i]);
            ranks[i].score += fabsf(differences[i][j]);
        }
    }
    qsort(ranks, count, sizeof(Rank), func_168950);
    best = ranks[0].index;
    id = ids[best];
    if (id != *preferred) {
        limit = ranks[0].score + 0.5f;
        for (n = 0; n < count; n++) {
            if (ranks[n].score > limit)
                break;
            if (ids[ranks[n].index] == *preferred) {
                best = ranks[n].index;
                id = *preferred;
                break;
            }
        }
    }
    *preferred = id;
    base = angles[best];
    for (m = 0; m < count; m++) {
        ranks[m].index = m;
        ranks[m].score = WrapAngle(angles[m] - base);
    }
    qsort(ranks, count, sizeof(Rank), func_168988);
    for (first = 0; first < count; first++) {
        for (second = first + 1; second < count; second++) {
            difference = differences[ranks[first].index][ranks[second].index];
            if (fabsf(difference) < gap) {
                if (difference > 0.00001f || ((IsZero(difference, 0.00001f) & 0xFF) && ranks[second].score > 0.0f))
                    shift = gap - difference;
                else
                    shift = -gap - difference;
                angles[ranks[second].index] += shift;
                for (k = 0; k < count; k++) {
                    differences[ranks[second].index][k] -= shift;
                    differences[k][ranks[second].index] += shift;
                }
            }
        }
    }
}
