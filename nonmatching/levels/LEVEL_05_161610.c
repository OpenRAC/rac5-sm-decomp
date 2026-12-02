/* LEVEL_05.REL 0x161610, 788-byte body.
 * Sorts angular endpoints by magnitude and tests each endpoint outside the angular exclusions.
 * The pinned route links 816 of 788 bytes, with 148 differing words from +0x8.
 * Recover the loop lifetimes and the three-component position argument contract before retrying call scheduling.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Point;

typedef struct {
    void *actor;
    float *position_xz;
} Placement;

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern int func_162020(const void *, const void *);
extern int func_02E5C8(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float angle)
{
    const float pi = 3.14159265358979323846f;
    const float tau = 6.28318530717958647692f;

    angle = fmodf(angle, tau);
    if (angle < -pi)
        angle += tau;
    else if (angle >= pi)
        angle -= tau;
    return angle;
}

int func_161610(Placement *placement, float *angles, unsigned int count,
                unsigned int selection, const Point *origin, float radius)
{
    const float half_arc = 0.78539816339744830962f;
    float endpoints[24];
    float centers[12];
    float point[4];
    const float selected = angles[selection];
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; i++) {
        float relative = angles[i] - selected;
        endpoints[2 * i] = wrap_angle(relative + half_arc);
        endpoints[2 * i + 1] = wrap_angle(relative - half_arc);
        centers[i] = wrap_angle(relative);
    }

    qsort(endpoints, 2 * count, sizeof(endpoints[0]), func_162020);
    for (i = 0; i < 2 * count; i++) {
        float angle;
        for (j = 0; j < count; j++) {
            if (fabsf(centers[j] - endpoints[i]) < half_arc)
                break;
        }
        if (j != count)
            continue;

        angle = endpoints[i] + selected;
        point[0] = origin->x + radius * cosf(angle);
        point[1] = origin->y;
        point[2] = origin->z + radius * sinf(angle);
        /* The original call supplies only the three initialized position components. */
        if (func_02E5C8((unsigned char *)placement->position_xz, point, 1, 0.75f)) {
            angles[selection] = angle;
            placement->position_xz[0] = point[0];
            placement->position_xz[1] = point[2];
            return 1;
        }
    }
    return 0;
}
