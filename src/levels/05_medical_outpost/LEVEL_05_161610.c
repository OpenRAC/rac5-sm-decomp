/* RAC5 role
 * Symbol: func_161610
 * Name: FindFreeAngleSlot
 * Kind: descriptive
 * Subsystem: Actors / Formation slots
 * Confidence: high
 * Behavior: Looks for a free place on a circle for one slot. It takes the
 *   offsets of all current angles from the selected one, wraps them to half a
 *   turn either way, and builds two candidates for each, 45 degrees on either
 *   side. The sorted candidates are tried in order: one that is less than 45
 *   degrees from any offset is skipped, and the point on the circle at the
 *   remaining angle is tested with func_02E5C8. The first accepted candidate
 *   becomes the slot's angle and its planar place, and the result is 1; when
 *   none fits it is 0.
 * Evidence: fmodf, qsort, cosf and sinf are named imports, the constants are
 *   pi, two pi and a quarter of pi, and func_02E5C8 accepts a point by its
 *   trigger volume and vector tests.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x161610; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x161610 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Place;

typedef struct {
    void *actor;
    Place *place;
} Slot;

extern float fmodf(float value, float period);
extern float fabsf(float value);
extern float cosf(float angle);
extern float sinf(float angle);
extern void qsort(void *base, unsigned int count, unsigned int width,
                  int (*compare)(const void *, const void *));
extern int func_162020(const void *left, const void *right);
extern int func_02E5C8(Place *place, Vec3 *target, int check, float radius);

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static __inline__ void PointOnCircle(Vec3 *d, const Vec3 *center, float radius, float angle)
{
    d->x = center->x + radius * cosf(angle);
    d->y = center->y;
    d->z = center->z + radius * sinf(angle);
}

int func_161610(Slot *slot, float *angles, unsigned int count,
                unsigned int selected, const Vec3 *center, float radius)
{
    float candidates[24];
    float offsets[12];
    unsigned int i;
    unsigned int k;
    unsigned int n;
    unsigned int total;
    unsigned int j;
    float base = angles[selected];

    n = 0;
    for (i = 0; i < count; i++) {
        float offset = angles[i] - base;

        candidates[2 * n] = WrapAngle(offset + 0.7853982f);
        candidates[2 * n + 1] = WrapAngle(offset - 0.7853982f);
        offsets[n++] = WrapAngle(offset);
    }
    total = 2 * n;
    qsort(candidates, total, sizeof(float), func_162020);
    for (k = 0; k < total; k++) {
        int free = 1;

        for (j = 0; j < n; j++) {
            if (fabsf(offsets[j] - candidates[k]) < 0.7853982f) {
                free = 0;
                break;
            }
        }
        if (free) {
            float angle = candidates[k] + base;
            Vec3 target;

            PointOnCircle(&target, center, radius, angle);
            if (func_02E5C8(slot->place, &target, 1, 0.75f)) {
                angles[selected] = angle;
                slot->place->x = target.x;
                slot->place->z = target.z;
                return 1;
            }
        }
    }
    return 0;
}
