/* RAC5 role
 * Symbol: func_0E2170
 * Name: NearestPointOnTriangle
 * Kind: descriptive
 * Subsystem: Geometry / Distance
 * Confidence: high
 * Behavior: Finds the point of a triangle that is nearest to a position.
 *   func_0E1CE0 gives the squared distance and three corner weights. When the
 *   distance is below the limit, the function writes the weighted sum of the
 *   three corners to the output and returns 1. Otherwise it returns 0 and
 *   writes nothing.
 * Evidence: func_0E1CE0 is documented as the squared distance between a
 *   point and a triangle with three weights as output, and the output is the
 *   sum of the three corners each multiplied by its own weight.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0E2170, LEVEL_21.REL + 0x0E2170; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0E2170 */
typedef struct {
    float x, y, z;
} Vec3;

extern float func_0E1CE0(Vec3 *weights, const Vec3 *position, const Vec3 *a, const Vec3 *b, const Vec3 *c);

int func_0E2170(Vec3 *out, const Vec3 *position, const Vec3 *a, const Vec3 *b, const Vec3 *c, float limit)
{
    Vec3 weights;

    if (func_0E1CE0(&weights, position, a, b, c) < limit) {
        float ax = a->x, ay = a->y, az = a->z;
        float bx = b->x, by = b->y, bz = b->z;
        float cx = c->x, cy = c->y, cz = c->z;

        out->x = ax * weights.x + bx * weights.y + cx * weights.z;
        out->y = ay * weights.x + by * weights.y + cy * weights.z;
        out->z = az * weights.x + bz * weights.y + cz * weights.z;
        return 1;
    }
    return 0;
}
