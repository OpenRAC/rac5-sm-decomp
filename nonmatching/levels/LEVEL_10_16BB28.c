/* LEVEL_10.REL:0x16BB28.
 * The pinned route links 804 of 788 bytes, with 150 differing words.
 * First differing word at +0x0.
 * Reopen after reviewing the inline angle-wrap schedule and the fourth lane supplied to the position test.
 */
struct WalkEntry {
    void *entity;
    unsigned char *walkable;
};

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern float fabsf(float);
extern int func_16C538(const void *, const void *);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_030C98(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float angle)
{
    const float pi = 3.1415927f;
    const float two_pi = 6.2831855f;
    float wrapped = fmodf(angle, two_pi);
    if (wrapped < -pi)
        return wrapped + two_pi;
    if (pi <= wrapped)
        return wrapped - two_pi;
    return wrapped;
}

int func_16BB28(struct WalkEntry *entry, float *angles, unsigned int count,
                 unsigned int index, const float *origin, float radius)
{
    const float spread = 0.7853982f;
    float ends[24];
    float centers[12];
    float angle_origin = angles[index];
    /* The retail path assigns x, y and z before the position test. */
    float point[4];
    unsigned int i;

    for (i = 0; i < count; i++) {
        float relative = angles[i] - angle_origin;
        ends[2 * i] = wrap_angle(relative + spread);
        ends[2 * i + 1] = wrap_angle(relative - spread);
        centers[i] = wrap_angle(relative);
    }
    qsort(ends, count * 2, sizeof(float), func_16C538);
    for (i = 0; i < count * 2; i++) {
        unsigned int j;
        float candidate = ends[i];

        for (j = 0; j < count; j++) {
            if (fabsf(centers[j] - candidate) < spread)
                break;
        }
        if (j == count) {
            float angle = candidate + angle_origin;
            float x = radius * cosf(angle);
            point[0] = origin[0] + x;
            point[1] = origin[1];
            point[2] = origin[2] + radius * sinf(angle);
            if (func_030C98(entry->walkable, point, 1, 0.75f)) {
                angles[index] = angle;
                *(float *)entry->walkable = point[0];
                *(float *)(entry->walkable + 4) = point[2];
                return 1;
            }
        }
    }
    return 0;
}
