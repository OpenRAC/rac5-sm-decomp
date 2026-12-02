/* USA LEVEL_01.REL at 0x11C130. Retained C candidate.
 * Pinned link: 324 of 336 bytes, 80 differing words, first at +0x0.
 * Reopen when this check is possible. Resolve the local helper ABI and the preserved registers around the sqrt fallback.
 */
typedef struct {
    float x, y, z;
} Vec3;

extern int func_11BB18(float *fraction, Vec3 *normal, const Vec3 *origin,
                       const Vec3 *local_direction, const Vec3 *extents,
                       const Vec3 *local_scale, const Vec3 *basis_x,
                       const Vec3 *basis_y, const Vec3 *basis_z, float limit);
extern float sqrtf(float value);

int func_11C130(float *fraction, Vec3 *normal, const Vec3 *origin,
                const Vec3 *direction, const Vec3 *extents, const Vec3 *scale,
                const Vec3 *basis_x, const Vec3 *basis_y, const Vec3 *basis_z,
                float limit, float length_squared)
{
    Vec3 local_direction;
    Vec3 local_scale;
    Vec3 result;
    float inverse_length;

    local_direction.x = direction->x * basis_x->x +
                        direction->y * basis_x->y + direction->z * basis_x->z;
    local_direction.z = direction->x * basis_z->x +
                        direction->y * basis_z->y + direction->z * basis_z->z;
    local_direction.y = direction->x * basis_y->x +
                        direction->y * basis_y->y + direction->z * basis_y->z;
    local_scale.x = length_squared * scale->x;
    local_scale.y = length_squared * scale->y;
    local_scale.z = length_squared * scale->z;
    if (!func_11BB18(fraction, &result, origin, &local_direction, extents,
                     &local_scale, basis_x, basis_y, basis_z, limit))
        return 0;

    inverse_length = 1.0f / sqrtf(length_squared);
    normal->x = inverse_length * result.x;
    normal->z = inverse_length * result.z;
    normal->y = inverse_length * result.y;
    return 1;
}
