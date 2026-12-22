/* RAC5 role
 * Symbol: func_11B090
 * Name: GrowBoxBySphere
 * Kind: descriptive
 * Subsystem: Vector math / Bounds
 * Confidence: high
 * Behavior: Enlarges an axis-aligned box so that it contains the cube around
 *   a sphere. Each minimum becomes the smaller of its old value and center
 *   minus radius, and each maximum the larger of its old value and center plus
 *   radius. Returns nothing.
 * Evidence: Each new value is half of the sum minus or plus the absolute
 *   difference of the two candidates, which selects the smaller or the larger
 *   one. The caller passes a box, a point on a moving path and a radius.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11B090, LEVEL_02.REL + 0x1213D8,
 *   LEVEL_03.REL + 0x119298 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11B090 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float fabsf(float x);

static __inline__ float Min(float a, float b)
{
    float difference = b - a;

    return (a + b - fabsf(difference)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float difference = b - a;

    return (a + b + fabsf(difference)) * 0.5f;
}

void func_11B090(Vec3 *minimum, Vec3 *maximum, const Vec3 *center, float radius)
{
    float lowX = center->x - radius;
    float lowY = center->y - radius;
    float lowZ = center->z - radius;
    float highX = center->x + radius;
    float highY = center->y + radius;
    float highZ = center->z + radius;

    lowX = Min(minimum->x, lowX);
    lowY = Min(minimum->y, lowY);
    lowZ = Min(minimum->z, lowZ);
    highX = Max(maximum->x, highX);
    highY = Max(maximum->y, highY);
    highZ = Max(maximum->z, highZ);
    minimum->x = lowX;
    minimum->y = lowY;
    minimum->z = lowZ;
    maximum->x = highX;
    maximum->y = highY;
    maximum->z = highZ;
}
