/* RAC5 role
 * Symbol: func_129508
 * Name: SlerpDirection
 * Kind: descriptive
 * Subsystem: Vector math / Interpolation
 * Confidence: high
 * Behavior: Rotates the vector from toward the vector to by the given
 *   fraction of the angle between them, around the normalized cross product of
 *   the two, and writes the result to out. When the squared length of the
 *   cross product is below 2.384e-7, out receives a copy of to.
 * Evidence: atan2f of the cross length and the dot product gives the angle,
 *   cosf and a square root give cosine and sine, and the result is the
 *   projection on the axis plus the cosine and sine parts. Callers pass 0 to 1
 *   fractions; the original name is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x129508, LEVEL_02.REL + 0x12F8B8,
 *   LEVEL_03.REL + 0x127770 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x129508 */
typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float value);
extern float atan2f(float y, float x);
extern float cosf(float value);

void func_129508(float fraction, Vec3 *out, const Vec3 *from, const Vec3 *to)
{
    float ax, ay, az;
    float bx, by, bz;
    float nx, ny, nz;
    float length_squared;

    ax = from->x;
    ay = from->y;
    az = from->z;
    bx = to->x;
    by = to->y;
    bz = to->z;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    length_squared = nx * nx + ny * ny + nz * nz;
    if (length_squared < 2.384185791015625e-7f) {
        *out = *to;
    } else {
        float length = sqrtf(length_squared);
        float angle = fraction * atan2f(length, ax * bx + ay * by + az * bz);
        float inv = 1.0f / length;
        float ux = nx * inv;
        float uy = ny * inv;
        float uz = nz * inv;
        float cosine = cosf(angle);
        float sine = sqrtf(1.0f - cosine * cosine);
        float projection;
        float cx, cy, cz;
        float px, py, pz;
        float dx, dy, dz;

        if (angle < 0.0f)
            sine = -sine;
        projection = ax * ux + ay * uy + az * uz;
        cx = uy * az - uz * ay;
        cy = uz * ax - ux * az;
        cz = ux * ay - uy * ax;
        px = ux * projection;
        py = uy * projection;
        pz = uz * projection;
        dx = cosine * (ax - px);
        dy = cosine * (ay - py);
        dz = cosine * (az - pz);
        out->x = px + dx + sine * cx;
        out->y = py + dy + sine * cy;
        out->z = pz + dz + sine * cz;
    }
}
