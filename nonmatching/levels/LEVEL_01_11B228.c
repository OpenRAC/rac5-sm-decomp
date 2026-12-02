/* USA LEVEL_01.REL at 0x11B228. Retained C candidate.
 * Pinned link: 292 of 284 bytes, 66 differing words, first at +0x8.
 * Reopen when this check is possible. Verify all seven arguments and recover the projection intermediate lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_11B228(Vec3 *lo, Vec3 *hi, const Vec3 *center,
                 const Vec3 *half, const Vec3 *basis_x,
                 const Vec3 *basis_y, const Vec3 *basis_z)
{
    float x = center->x * basis_x->x + center->y * basis_y->x +
              center->z * basis_z->x;
    float y = center->x * basis_x->y + center->y * basis_y->y +
              center->z * basis_z->y;
    float z = center->x * basis_x->z + center->y * basis_y->z +
              center->z * basis_z->z;
    float half_x = __builtin_fabsf(basis_x->x) * half->x +
                   __builtin_fabsf(basis_y->x) * half->y +
                   __builtin_fabsf(basis_z->x) * half->z;
    float half_y = __builtin_fabsf(basis_x->y) * half->x +
                   __builtin_fabsf(basis_y->y) * half->y +
                   __builtin_fabsf(basis_z->y) * half->z;
    float half_z = __builtin_fabsf(basis_x->z) * half->x +
                   __builtin_fabsf(basis_y->z) * half->y +
                   __builtin_fabsf(basis_z->z) * half->z;

    lo->x = x - half_x;
    lo->y = y - half_y;
    lo->z = z - half_z;
    hi->x = x + half_x;
    hi->y = y + half_y;
    hi->z = z + half_z;
}
