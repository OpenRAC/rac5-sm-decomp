/* LEVEL_09.REL 0x161EB8..0x1621CC (exclusive).
 * 816/788 linked bytes, first differing byte +0x8.
 * Verify the comparator contract and the angle and center array bounds from callers.
 */
struct Vec3 {
    float x, y, z;
};

struct Query {
    void *entity;
    unsigned char *record;
};

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_1628C8(const void *, const void *);
extern int func_02F468(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

int func_161EB8(struct Query *query, float *angles, unsigned int count,
                unsigned int index, const struct Vec3 *origin, float distance)
{
    float edges[24];
    float centers[12];
    float initial = angles[index];
    unsigned int i, j;

    for (i = 0; i < count; ++i) {
        float angle = angles[i] - initial;
        edges[2 * i] = wrap_angle(angle + 0.7853982f);
        edges[2 * i + 1] = wrap_angle(angle - 0.7853982f);
        centers[i] = wrap_angle(angle);
    }

    qsort(edges, 2 * count, sizeof(edges[0]), func_1628C8);
    for (i = 0; i < 2 * count; ++i) {
        for (j = 0; j < count; ++j) {
            if (fabsf(centers[j] - edges[i]) < 0.7853982f)
                break;
        }

        if (j == count) {
            struct Vec3 candidate;
            float angle = edges[i] + initial;
            candidate.x = origin->x + distance * cosf(angle);
            candidate.y = origin->y;
            candidate.z = origin->z + distance * sinf(angle);
            if (func_02F468(query->record, &candidate.x, 1, 0.75f)) {
                angles[index] = angle;
                ((float *)query->record)[0] = candidate.x;
                ((float *)query->record)[1] = candidate.z;
                return 1;
            }
        }
    }
    return 0;
}
