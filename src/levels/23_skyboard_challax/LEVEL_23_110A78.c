/* RAC5 role
 * Symbol: func_110A78
 * Name: IntersectAcceleratedPointCylinder
 * Kind: descriptive
 * Subsystem: Collision / Math
 * Confidence: high
 * Behavior: Finds when a point with a start position, a velocity and an
 *   acceleration first touches the surface of an endless cylinder given by an
 *   origin, an axis and a radius. It builds two directions across the axis,
 *   projects the motion on them and solves the resulting quartic, or a
 *   quadratic when the sideways acceleration is almost 0. It returns 1 and
 *   stores the time and the position along the axis when a root lies between 0
 *   and the limit, else it returns 0. A point with no sideways motion counts
 *   as touching at time 0 when it starts inside.
 * Evidence: func_113798 returns the real roots of a monic quartic and is
 *   called with the coefficients of the squared distance divided by a quarter
 *   of the squared acceleration. The outputs are read as a hit time and a hit
 *   height by the sphere sweep that calls this function.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x110A78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x110A78 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float sqrtf(float x);
extern int func_113798(float *roots, float a, float b, float c, float d);

static __inline__ float Dot(const Vec3 *v, float x, float y, float z)
{
    return v->x * x + v->y * y + v->z * z;
}

static __inline__ float Dot2(float ax, float ay, float bx, float by)
{
    return ax * bx + ay * by;
}

static __inline__ float Dot3(float ax, float ay, float az, float bx, float by, float bz)
{
    return ax * bx + ay * by + az * bz;
}

int func_110A78(float *time, float *height, const Vec3 *point, const Vec3 *velocity, const Vec3 *acceleration,
                const Vec3 *origin, const Vec3 *axis, float limit, float radius)
{
    float ax = axis->x;
    float ay = axis->y;
    float az = axis->z;
    float ux, uy, uz;
    float vx, vy, vz;
    float dx, dy, dz;
    float au, av, du, dv, qu, qv;
    float along, speed, push;
    float aa, qq, dq, dd, square;
    float t;
    float flat = ax * ax + az * az;

    if (flat > 2.384185791015625e-07f) {
        float length = sqrtf(flat);
        float inverse = 1.0f / length;

        ux = az * inverse;
        uy = 0.0f;
        uz = -ax * inverse;
        vx = ay * uz;
        vy = length;
        vz = -ay * ux;
    } else {
        float steep = ay * ay + az * az;
        float length = sqrtf(steep);
        float inverse = 1.0f / length;

        vx = 0.0f;
        vy = az * inverse;
        vz = -ay * inverse;
        ux = length;
        uy = vz * ax;
        uz = -vy * ax;
    }
    square = radius * radius;
    dx = point->x - origin->x;
    dy = point->y - origin->y;
    dz = point->z - origin->z;
    du = Dot3(dx, dy, dz, ux, uy, uz);
    dv = Dot3(dx, dy, dz, vx, vy, vz);
    along = Dot3(dx, dy, dz, ax, ay, az);
    qu = Dot(velocity, ux, uy, uz);
    qv = Dot(velocity, vx, vy, vz);
    speed = Dot(velocity, ax, ay, az);
    au = Dot(acceleration, ux, uy, uz);
    av = Dot(acceleration, vx, vy, vz);
    push = Dot(acceleration, ax, ay, az);
    aa = Dot2(au, av, au, av);
    qq = Dot2(qu, qv, qu, qv);
    dq = Dot2(du, dv, qu, qv);
    dd = Dot2(du, dv, du, dv);
    if (__builtin_fabsf(aa) < 6.103515625e-05f) {
        if (qq < 2.384185791015625e-07f) {
            if (dd > square)
                return 0;
            t = 0.0f;
        } else {
            float rest = dq * dq - qq * (dd - square);
            float inverse, middle, root, first, second;

            if (rest < 0.0f)
                return 0;
            inverse = 1.0f / qq;
            middle = -dq * inverse;
            root = sqrtf(rest) * inverse;
            first = middle - root;
            second = middle + root;
            if (first >= 0.0f && first <= limit)
                t = first;
            else if (second >= 0.0f && second <= limit)
                t = second;
            else
                return 0;
        }
    } else {
        float roots[4];
        float scale = 1.0f / aa * 4.0f;
        float best;
        int count;
        int i;

        count = func_113798(roots, scale * Dot2(qu, qv, au, av), scale * (Dot2(du, dv, au, av) + qq), scale * (dq + dq),
                            scale * (dd - square));
        best = 1.0000000150474662e+30f;
        for (i = 0; i < count; i++) {
            float root = roots[i];

            if (root >= 0.0f && root <= limit && root < best)
                best = root;
        }
        t = best;
        if (t == 1.0000000150474662e+30f)
            return 0;
    }
    *time = t;
    *height = along + speed * t + push * 0.5f * t * t;
    return 1;
}
