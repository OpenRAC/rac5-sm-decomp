/* RAC5 role
 * Symbol: func_0E2C28
 * Name: SweepUnitSphereTriangle
 * Kind: descriptive
 * Subsystem: Collision / Swept sphere
 * Confidence: high
 * Behavior: Moves a unit sphere from the origin along the positive z axis
 *   and finds its first contact with a triangle within the given length. After
 *   a bounding box and a facing test it tries the triangle plane, then the
 *   three corners, then the three edges. On a hit it writes the distance and
 *   the three barycentric weights of the contact point and returns 1,
 *   otherwise 0.
 * Evidence: The corner tests solve 1 - (x*x + y*y) with sqrtf, the edge
 *   tests solve the matching quadratic, and the weights always add up to one.
 *   The caller runs func_0E2C28 on each triangle of a list and keeps the
 *   smallest distance. The space scaling that makes the sphere a unit sphere
 *   is done by the callers and is not visible here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0E2C28, LEVEL_21.REL + 0x0E2C28; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0E2C28 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float sqrtf(float x);
extern float fabsf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Min(float a, float b)
{
    float distance = fabsf(b - a);

    return (a + b - distance) * 0.5f;
}

static inline float Max(float a, float b)
{
    float distance = fabsf(b - a);

    return (a + b + distance) * 0.5f;
}

int func_0E2C28(float *out, Vec3 *weights, Vec3 *a, Vec3 *b, Vec3 *c, float length)
{
    float half = length * 0.5f;
    float ax = a->x;
    float ay = a->y;
    float az = a->z;
    float bx = b->x;
    float by = b->y;
    float bz = b->z;
    float cx = c->x;
    float cy = c->y;
    float cz = c->z;
    float low_x, low_y, low_z;
    float high_x, high_y, high_z;
    float center_x, center_y, center_z;
    float extent_x, extent_y, extent_z;
    float abx, aby, abz;
    float cax, cay, caz;
    float nx, ny, nz;
    float square;
    float best;
    float wx, wy, wz;
    float a_flat, b_flat, c_flat;

    low_x = Min(ax, Min(bx, cx));
    low_y = Min(ay, Min(by, cy));
    low_z = Min(az, Min(bz, cz));
    high_x = Max(ax, Max(bx, cx));
    high_y = Max(ay, Max(by, cy));
    high_z = Max(az, Max(bz, cz));
    center_x = (low_x + high_x) * 0.5f;
    center_y = (low_y + high_y) * 0.5f;
    center_z = (low_z + high_z) * 0.5f;
    extent_x = center_x - low_x;
    extent_y = center_y - low_y;
    extent_z = center_z - low_z;

    if (fabsf(center_x) > extent_x + 1.0f)
        return 0;
    if (fabsf(center_y) > extent_y + 1.0f)
        return 0;
    if (fabsf(center_z - half) > extent_z + half)
        return 0;
    abx = bx - ax;
    aby = by - ay;
    abz = bz - az;
    cax = ax - cx;
    cay = ay - cy;
    caz = az - cz;
    nz = abx * cay - aby * cax;
    if (nz < 0.0f)
        return 0;
    nx = aby * caz - abz * cay;
    ny = abz * cax - abx * caz;
    square = nx * nx + ny * ny + nz * nz;
    if (square < 2.3841858e-07f)
        return 0;
    {
        float scale = -(1.0f / Sqrt(square));
        float ux = nx * scale;
        float uy = ny * scale;
        float uz = nz * scale;
        float d = -(ux * ax + uy * ay + uz * az);

        if (uz > -0.001f) {
            if (fabsf(d) >= 1.0f)
                return 0;
        } else {
            float offset;
            float reach;
            float dx, dy;
            float px, py;
            float qx, qy;
            float rx, ry;
            float u, v, w;

            if (fabsf(d + half * uz) > 1.0f - half * uz)
                return 0;
            offset = (1.0f - d - fabsf(1.0f - d)) * 0.5f;
            reach = offset + d;
            dx = reach * ux;
            dy = reach * uy;
            px = ax + dx;
            py = ay + dy;
            qx = bx + dx;
            qy = by + dy;
            rx = cx + dx;
            ry = cy + dy;
            v = rx * py - px * ry;
            w = px * qy - qx * py;
            u = qx * ry - rx * qy;
            if (w * u >= 0.0f && u * v >= 0.0f) {
                float sum = w + v + u;
                float inverse = 1.0f / sum;

                *out = offset / uz;
                weights->y = v * inverse;
                weights->z = w * inverse;
                weights->x = 1.0f - weights->y - weights->z;
                return 1;
            }
        }
    }
    best = length;
    a_flat = ax * ax + ay * ay;
    b_flat = bx * bx + by * by;
    c_flat = cx * cx + cy * cy;
    {
        float rest = 1.0f - a_flat;

        if (rest >= 0.0f) {
            float t = az - Sqrt(rest);

            if (t < best && t >= 0.0f) {
                best = t;
                wx = 1.0f;
                wy = 0.0f;
                wz = 0.0f;
            }
        }
    }
    {
        float rest = 1.0f - b_flat;

        if (rest >= 0.0f) {
            float t = bz - Sqrt(rest);

            if (t < best && t >= 0.0f) {
                best = t;
                wx = 0.0f;
                wy = 1.0f;
                wz = 0.0f;
            }
        }
    }
    {
        float rest = 1.0f - c_flat;

        if (rest >= 0.0f) {
            float t = cz - Sqrt(rest);

            if (t < best && t >= 0.0f) {
                best = t;
                wx = 0.0f;
                wy = 0.0f;
                wz = 1.0f;
            }
        }
    }
    {
        float flat, full, along, dot, size, side, rest;

        flat = abx * abx + aby * aby;
        full = flat + abz * abz;
        along = abx * ax + aby * ay;
        dot = along + abz * az;
        size = a_flat + az * az;
        side = flat * az - abz * along;
        rest = side * side + flat * (full - full * size + dot * dot);

        if (rest >= 0.0f && flat >= 2.3841858e-07f) {
            float t = (side - Sqrt(rest)) / flat;
            float s = (abz * t - dot) / full;

            if (fabsf(t - best * 0.5f) <= best * 0.5f && fabsf(s - 0.5f) <= 0.5f) {
                best = t;
                wx = 1.0f - s;
                wy = s;
                wz = 0.0f;
            }
        }
    }
    {
        float bcx = cx - bx;
        float bcy = cy - by;
        float bcz = cz - bz;
        float flat, full, along, dot, size, side, rest;

        flat = bcx * bcx + bcy * bcy;
        full = flat + bcz * bcz;
        along = bcx * bx + bcy * by;
        dot = along + bcz * bz;
        size = b_flat + bz * bz;
        side = flat * bz - bcz * along;
        rest = side * side + flat * (full - full * size + dot * dot);

        if (rest >= 0.0f && flat >= 2.3841858e-07f) {
            float t = (side - Sqrt(rest)) / flat;
            float s = (bcz * t - dot) / full;

            if (fabsf(t - best * 0.5f) <= best * 0.5f && fabsf(s - 0.5f) <= 0.5f) {
                best = t;
                wx = 0.0f;
                wy = 1.0f - s;
                wz = s;
            }
        }
    }
    {
        float flat, full, along, dot, size, side, rest;

        flat = cax * cax + cay * cay;
        full = flat + caz * caz;
        along = cax * cx + cay * cy;
        dot = along + caz * cz;
        size = c_flat + cz * cz;
        side = flat * cz - caz * along;
        rest = side * side + flat * (full - full * size + dot * dot);

        if (rest >= 0.0f && flat >= 2.3841858e-07f) {
            float t = (side - Sqrt(rest)) / flat;
            float s = (caz * t - dot) / full;

            if (fabsf(t - best * 0.5f) <= best * 0.5f && fabsf(s - 0.5f) <= 0.5f) {
                best = t;
                wx = s;
                wy = 0.0f;
                wz = 1.0f - s;
            }
        }
    }
    if (best < length) {
        *out = best;
        weights->x = wx;
        weights->y = wy;
        weights->z = wz;
        return 1;
    }
    return 0;
}
