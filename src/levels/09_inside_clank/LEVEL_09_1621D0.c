/* RAC5 role
 * Symbol: func_1621D0
 * Name: SpreadAngles
 * Kind: descriptive
 * Subsystem: Artificial intelligence / Squad placement
 * Confidence: high
 * Behavior: Spreads up to twelve angles so that no two of them are closer
 *   than the given limit. It builds the table of wrapped differences and picks
 *   the angle with the smallest sum of distances as the leader, but keeps the
 *   current leader when its sum is at most half a unit larger. The leader is
 *   stored. The angles are then sorted by their offset from the leader, and of
 *   each pair that is too close the later one is moved away and the table is
 *   corrected.
 * Evidence: fmodf wraps the differences, qsort sorts the ranks first with
 *   func_162890 by sum and then with func_1628C8 by offset, and the input
 *   angles are changed in place. The id array is only compared with the stored
 *   leader; its element type is taken from the registers.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1621D0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1621D0 */
typedef struct {
    float key;
    int index;
} Rank;

extern float fmodf(float x, float y);
extern float fabsf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_162890(const void *a, const void *b);
extern int func_1628C8(const void *a, const void *b);

static __inline__ float WrapAngle(float a)
{
    float r = fmodf(a, 6.2831854820251465f);

    if (r < -3.1415927410125732f) {
        r += 6.2831854820251465f;
    } else if (r >= 3.1415927410125732f) {
        r -= 6.2831854820251465f;
    }
    return r;
}

static __inline__ unsigned char IsZero(float value)
{
    if (!(fabsf(value) <= 9.999999747378752e-06f))
        return 0;
    return 1;
}

void func_1621D0(float *angles, const int *ids, unsigned int count, int *current, float limit)
{
    float difference[12][12];
    Rank ranks[12];
    unsigned int row;
    unsigned int column;
    unsigned int place;
    unsigned int item;
    unsigned int first;
    unsigned int second;
    unsigned int other;
    int best;
    int id;
    float base;

    for (row = 0; row < count; row++) {
        ranks[row].key = 0.0f;
        ranks[row].index = row;
        for (column = 0; column < count; column++) {
            difference[row][column] = WrapAngle(angles[column] - angles[row]);
            ranks[row].key += fabsf(difference[row][column]);
        }
    }
    qsort(ranks, count, sizeof(Rank), func_162890);
    best = ranks[0].index;
    id = ids[best];
    if (id != *current) {
        float range = ranks[0].key + 0.5f;

        for (place = 0; place < count && !(ranks[place].key > range); place++) {
            int index = ranks[place].index;

            if (ids[index] == *current) {
                best = index;
                id = ids[index];
                break;
            }
        }
    }
    *current = id;
    base = angles[best];
    for (item = 0; item < count; item++) {
        ranks[item].index = item;
        ranks[item].key = WrapAngle(angles[item] - base);
    }
    qsort(ranks, count, sizeof(Rank), func_1628C8);
    for (first = 0; first < count; first++) {
        for (second = first + 1; second < count; second++) {
            float d = difference[ranks[first].index][ranks[second].index];

            if (fabsf(d) < limit) {
                float step;

                if (d > 9.999999747378752e-06f || (IsZero(d) && ranks[second].key > 0.0f))
                    step = limit - d;
                else
                    step = -limit - d;
                angles[ranks[second].index] += step;
                for (other = 0; other < count; other++) {
                    difference[ranks[second].index][other] -= step;
                    difference[other][ranks[second].index] += step;
                }
            }
        }
    }
}
