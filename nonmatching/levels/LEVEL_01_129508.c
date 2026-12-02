/* The divpad build fills the 584-byte body with four named import sites and
 * 78 differing words from 0x08 at the representative placement. Reopen with
 * evidence for the original normalization and rotation temporary lifetimes. */
typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float value);
extern float atan2f(float y, float x);
extern float cosf(float value);

void func_129508(float fraction, Vec3 *out, const Vec3 *from, const Vec3 *to)
{
    float bx = to->x;
    float az = from->z;
    float ay = from->y;
    float by = to->y;
    float bz = to->z;
    float ax = from->x;
    float nx = ay * bz - az * by;
    float ny = az * bx - ax * bz;
    float nz = ax * by - ay * bx;
    float length_squared = nx * nx + ny * ny + nz * nz;

    if (length_squared < 2.384185791015625e-7f) {
        *out = *to;
    } else {
        float length = sqrtf(length_squared);
        float angle = fraction * atan2f(length, ax * bx + ay * by + az * bz);
        float inv_length = 1.0f / length;
        float cosine;
        float sine;
        float projection;
        float px, py, pz;
        float cx, cy, cz;

        nx *= inv_length;
        ny *= inv_length;
        nz *= inv_length;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        projection = ax * nx + ay * ny + az * nz;
        px = nx * projection;
        py = ny * projection;
        pz = nz * projection;
        cx = ny * az - nz * ay;
        cy = nz * ax - nx * az;
        cz = nx * ay - ny * ax;
        out->z = (pz + cosine * (az - pz)) + sine * cz;
        out->x = (px + cosine * (ax - px)) + sine * cx;
        out->y = (py + cosine * (ay - py)) + sine * cy;
    }
}
