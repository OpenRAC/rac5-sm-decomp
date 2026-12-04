/* Rykan V, gnu-ee-trial-divpad: 1056/1104 bytes, first difference +0x4.
 * Recover the local byte-ID and score-array lifetimes and test the counted-loop shape.
 */

typedef struct {
    float score;
    unsigned int index;
} RankedAngle;

extern float fmodf(float value, float period);
extern float fabsf(float value);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));
extern int func_16E100(const void *left, const void *right);
extern int func_16E138(const void *left, const void *right);

static __inline__ float wrapAngle(float angle)
{
    float value = fmodf(angle, 6.2831854820251465f);
    if (value < -3.1415927410125732f)
        value += 6.2831854820251465f;
    else if (3.1415927410125732f <= value)
        value -= 6.2831854820251465f;
    return value;
}

void func_16DA40(float *angles, unsigned int count, unsigned char *preferred,
                 float minimumGap)
{
    float differences[8][8];
    RankedAngle ranks[8];
    unsigned int i, j, k;
    unsigned int anchor;
    float baseAngle;

    for (i = 0; i < count; ++i) {
        ranks[i].score = 0.0f;
        ranks[i].index = i;
        for (j = 0; j < count; ++j) {
            float delta = wrapAngle(angles[j] - angles[i]);
            differences[i][j] = delta;
            ranks[i].score += fabsf(delta);
        }
    }
    qsort(ranks, count, sizeof(ranks[0]), func_16E100);
    anchor = ranks[0].index;
    if (anchor != *preferred) {
        float limit = ranks[0].score + 0.5f;
        for (i = 0; i < count && !(limit < ranks[i].score); ++i) {
            unsigned int candidate = ranks[i].index;
            if (candidate == *preferred) {
                anchor = candidate;
                break;
            }
        }
    }
    *preferred = anchor;
    baseAngle = angles[anchor];

    for (i = 0; i < count; ++i) {
        ranks[i].index = i;
        ranks[i].score = wrapAngle(angles[i] - baseAngle);
    }
    qsort(ranks, count, sizeof(ranks[0]), func_16E138);

    for (i = 0; i < count; ++i) {
        for (j = i + 1; j < count; ++j) {
            unsigned int first = ranks[i].index;
            unsigned int second = ranks[j].index;
            float gap = differences[first][second];
            float shift;
            if (fabsf(gap) < minimumGap) {
                if (gap > 0.00001f || (fabsf(gap) <= 0.00001f && ranks[j].score > 0.0f))
                    shift = minimumGap - gap;
                else
                    shift = -minimumGap - gap;

                angles[second] += shift;
                for (k = 0; k < count; ++k) {
                    differences[second][k] -= shift;
                    differences[k][second] += shift;
                }
            }
        }
    }
}
