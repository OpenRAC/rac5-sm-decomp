/* RAC5 role
 * Symbol: func_127A78
 * Name: SweepCircleAgainstBox
 * Kind: descriptive
 * Subsystem: Collision / 2D sweep
 * Confidence: high
 * Behavior: Finds when a moving circle first touches a rectangle in the
 *   horizontal plane. The start point and the motion are turned into the frame
 *   of the box. For the side that faces the motion along each axis, the time
 *   at which the circle reaches the side is computed. If the contact lies
 *   inside the side, that time is stored; if it lies within the radius beyond
 *   the end, the circle is tested against the corner. The result is the side
 *   (1 and 2 for the first axis, 3 and 4 for the second) or 0 when nothing is
 *   touched before the limit.
 * Evidence: Called by LEVEL_04:0x1D57E0, the update callback of
 *   VehicleController, with a matrix, half sizes, a radius and a time limit.
 *   The box axes are the first and third rows of the matrix and its position
 *   is the fourth. func_126280 is the accepted test of a ray against a circle
 *   that stores the entry time.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x127A78; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x127A78 */
typedef struct {
    float x;
    float z;
    int more[0];
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

extern float fabsf(float x);
extern int func_126280(float *time, Vec2 *position, Vec2 *motion, float limit, Vec2 *center, float radius_squared);

static __inline__ float Dot2(const Vec4 *axis, const Vec2 *v)
{
    return axis->x * v->x + axis->z * v->z;
}

static __inline__ int TouchCorner(float *time, Vec2 *start, Vec2 *move, Vec2 corner, float limit, float radius)
{
    return func_126280(time, start, move, limit, &corner, radius * radius);
}

int func_127A78(float *time, const Vec2 *position, const Vec2 *motion, const Vec2 *half, const Matrix *box, float radius, float limit)
{
    Vec2 offset;
    Vec2 start;
    Vec2 move;
    float width;
    float depth;

    offset.x = position->x - box->position.x;
    offset.z = position->z - box->position.z;
    start.x = Dot2(&box->right, &offset);
    start.z = Dot2(&box->forward, &offset);
    move.x = Dot2(&box->right, motion);
    move.z = Dot2(&box->forward, motion);
    width = half->x + radius;
    depth = half->z + radius;
    if (move.x < -0.00001f) {
        float t = (width - start.x) / move.x;

        if (t <= limit) {
            float hit = start.z + move.z * t;
            float side = fabsf(hit);

            if (side < half->z && t >= -0.00001f) {
                *time = t;
                return 2;
            }
            if (side < depth) {
                if (TouchCorner(time, &start, &move, (Vec2){ half->x, hit > 0.0f ? half->z : -half->z }, limit, radius))
                    return 2;
            }
        }
    } else if (move.x > 0.00001f) {
        float t = (-width - start.x) / move.x;

        if (t <= limit) {
            float hit = start.z + move.z * t;
            float side = fabsf(hit);

            if (side < half->z && t >= -0.00001f) {
                *time = t;
                return 1;
            }
            if (side < depth) {
                if (TouchCorner(time, &start, &move, (Vec2){ -half->x, hit > 0.0f ? half->z : -half->z }, limit, radius))
                    return 1;
            }
        }
    }
    if (move.z < -0.00001f) {
        float t = (depth - start.z) / move.z;

        if (t <= limit) {
            float hit = start.x + move.x * t;
            float side = fabsf(hit);

            if (side < half->x && t >= -0.00001f) {
                *time = t;
                return 4;
            }
            if (side < width) {
                if (TouchCorner(time, &start, &move, (Vec2){ hit > 0.0f ? half->x : -half->x, half->z }, limit, radius))
                    return 4;
            }
        }
    } else if (move.z > 0.00001f) {
        float t = (-depth - start.z) / move.z;

        if (t <= limit) {
            float hit = start.x + move.x * t;
            float side = fabsf(hit);

            if (side < half->x && t >= -0.00001f) {
                *time = t;
                return 3;
            }
            if (side < width) {
                if (TouchCorner(time, &start, &move, (Vec2){ hit > 0.0f ? half->x : -half->x, -half->z }, limit, radius))
                    return 3;
            }
        }
    }
    return 0;
}
