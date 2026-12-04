/* USA LEVEL_01.REL at 0x11AFC0. Retained C candidate.
 * Pinned link: 204 of 204 bytes, 31 differing words, first at +0x4.
 * Reopen when this check is possible. Recover scalar bounds lifetimes and multiply operand order from the callers.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_11AFC0(Vec3 *lo, Vec3 *hi, const Vec3 *first_lo,
                 const Vec3 *first_hi, const Vec3 *second_lo,
                 const Vec3 *second_hi)
{
    float low_x = (first_lo->x + second_lo->x -
                   __builtin_fabsf(second_lo->x - first_lo->x)) * 0.5f;
    float low_y = (first_lo->y + second_lo->y -
                   __builtin_fabsf(second_lo->y - first_lo->y)) * 0.5f;
    float low_z = (first_lo->z + second_lo->z -
                   __builtin_fabsf(second_lo->z - first_lo->z)) * 0.5f;
    float high_x = (first_hi->x + second_hi->x +
                    __builtin_fabsf(second_hi->x - first_hi->x)) * 0.5f;
    float high_y = (first_hi->y + second_hi->y +
                    __builtin_fabsf(second_hi->y - first_hi->y)) * 0.5f;
    float high_z = (first_hi->z + second_hi->z +
                    __builtin_fabsf(second_hi->z - first_hi->z)) * 0.5f;

    lo->x = low_x;
    lo->y = low_y;
    lo->z = low_z;
    hi->z = high_z;
    hi->x = high_x;
    hi->y = high_y;
}
