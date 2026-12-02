/* LEVEL_03.REL 0x169938. Isolated pinned link gives 808/788 bytes and 152
 * differing words from +0x0. Searches sorted angle candidates using the
 * original margin and local absolute-angle comparator. Establish the fourth
 * probe lane's use and the caller's candidate-count bound, then recover the
 * original rejection loop and import-site schedule.
 */
struct NavMember {
    void *actor;
    unsigned char *query;
};

extern float fmodf(float, float);
extern float fabsf(float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_16A348(const void *, const void *);
extern int func_030648(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float angle)
{
    const float pi = 3.14159265358979323846f;
    const float turn = 6.28318530717958647692f;
    float reduced = fmodf(angle, turn);

    if (reduced < -pi)
        return reduced + turn;
    if (pi <= reduced)
        return reduced - turn;
    return reduced;
}

int func_169938(struct NavMember *member, float *angles, unsigned int count,
                unsigned int selected, const float *origin, float distance)
{
    const float margin = 0.78539816339744830962f;
    float candidates[24];
    float conflicts[12];
    float probe[4];
    float base = angles[selected];
    unsigned int i;

    for (i = 0; i < count; ++i) {
        float delta = angles[i] - base;
        candidates[2 * i] = wrap_angle(delta + margin);
        candidates[2 * i + 1] = wrap_angle(delta - margin);
        conflicts[i] = wrap_angle(delta);
    }

    qsort(candidates, 2 * count, sizeof(candidates[0]), func_16A348);
    for (i = 0; i < 2 * count; ++i) {
        unsigned int j;
        float candidate = candidates[i];
        float angle;

        for (j = 0; j < count; ++j) {
            if (fabsf(conflicts[j] - candidate) < margin)
                break;
        }
        if (j < count)
            continue;

        angle = candidate + base;
        probe[0] = origin[0] + distance * cosf(angle);
        probe[1] = origin[1];
        probe[2] = origin[2] + distance * sinf(angle);
        if (func_030648(member->query, probe, 1, 0.75f)) {
            angles[selected] = angle;
            ((float *)member->query)[0] = probe[0];
            ((float *)member->query)[1] = probe[2];
            return 1;
        }
    }
    return 0;
}
