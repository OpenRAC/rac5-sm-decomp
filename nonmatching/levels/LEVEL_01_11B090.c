/* USA LEVEL_01.REL at 0x11B090. Retained C candidate.
 * Pinned link: 216 of 216 bytes, 30 differing words, first at +0x4.
 * Reopen when this check is possible. Recover scalar bounds lifetimes across the input and output vector stores.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_11B090(Vec3 *lo, Vec3 *hi, const Vec3 *center, float radius)
{
    float left = center->x - radius;
    float bottom = center->y - radius;
    float near = center->z - radius;
    float right = center->x + radius;
    float top = center->y + radius;
    float far = center->z + radius;
    float low_x = (lo->x + left - __builtin_fabsf(left - lo->x)) * 0.5f;
    float low_y = (lo->y + bottom - __builtin_fabsf(bottom - lo->y)) * 0.5f;
    float low_z = (lo->z + near - __builtin_fabsf(near - lo->z)) * 0.5f;
    float high_x = (hi->x + right + __builtin_fabsf(right - hi->x)) * 0.5f;
    float high_y = (hi->y + top + __builtin_fabsf(top - hi->y)) * 0.5f;
    float high_z = (hi->z + far + __builtin_fabsf(far - hi->z)) * 0.5f;

    lo->x = low_x;
    lo->y = low_y;
    lo->z = low_z;
    hi->z = high_z;
    hi->x = high_x;
    hi->y = high_y;
}
