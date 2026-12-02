/* USA LEVEL_06.REL at 0x15D450, pinned / gnu-ee-trial.
 * Linked 816/788 bytes. 154 differing words, first at +0x0.
 * Revisit the three angle normalization paths and reconcile the temporary point and comparator contracts.
 */

typedef struct {
    void *object;
    unsigned char *limits;
} Entry;

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern int func_15DE60(const void *, const void *);
extern int func_02EC38(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float angle)
{
    const float pi = 3.1415927f;
    const float twice_pi = 6.2831855f;

    angle = fmodf(angle, twice_pi);
    if (angle < -pi)
        angle += twice_pi;
    else if (angle >= pi)
        angle -= twice_pi;
    return angle;
}

int func_15D450(Entry *entry, float *angles, unsigned int count,
                 unsigned int selected, const float *center, float radius)
{
    const float quarter_pi = 0.7853982f;
    float boundaries[24];
    float relative[12];
    float trial[4];
    float base = angles[selected];
    unsigned int i;
    unsigned int j;
    unsigned int boundary_count;

    for (i = 0; i < count; ++i) {
        float delta = angles[i] - base;
        boundaries[2 * i] = wrap_angle(delta + quarter_pi);
        boundaries[2 * i + 1] = wrap_angle(delta - quarter_pi);
        relative[i] = wrap_angle(delta);
    }

    boundary_count = 2 * count;
    qsort(boundaries, boundary_count, sizeof(boundaries[0]), func_15DE60);
    for (i = 0; i < boundary_count; ++i) {
        float angle;
        for (j = 0; j < count; ++j) {
            if (__builtin_fabsf(relative[j] - boundaries[i]) < quarter_pi)
                break;
        }
        if (j < count)
            continue;

        angle = boundaries[i] + base;
        trial[0] = center[0] + radius * cosf(angle);
        trial[1] = center[1];
        trial[2] = center[2] + radius * sinf(angle);
        /* The fourth lane in the caller's position interface is still under review. */
        trial[3] = 0.0f;
        if (func_02EC38(entry->limits, trial, 1, 0.75f)) {
            angles[selected] = angle;
            ((float *)entry->limits)[0] = trial[0];
            ((float *)entry->limits)[1] = trial[2];
            return 1;
        }
    }
    return 0;
}
