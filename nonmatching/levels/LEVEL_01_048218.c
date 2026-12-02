/* USA LEVEL_01.REL 0x048218, 660-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 636 bytes with 105 differing words,
 * first difference +0x4 in LEVEL_01.
 * Review and reconcile the 0484B0/063628 declarations with the float return
 * and destination register, then isolate the three-lane projection stores and
 * both sqrtf fallbacks.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[0x80];
    Vec4 basis_x, up, basis_z;
    char padB0[0x50];
    short state;
    char pad102[0x26a];
    int movement_mode;
} Actor;

extern float D_001F4668;

float func_048218(Actor *actor, Vec4 *out, float x, float z)
{
    float magnitude, threshold, projection, length_squared;
    Vec4 scaled_x, scaled_z, normal;
    float vx, vy, vz;

    if (x == 0.0f && z == 0.0f)
        return 0.0f;
    magnitude = __builtin_sqrtf(x * x + z * z);
    if (magnitude > 1.0f)
        magnitude = 1.0f;

    threshold = 0.15f;
    if (actor->state == 0)
        threshold = 0.2f;
    else if (((unsigned int)actor->movement_mode - 1u) < 2)
        threshold = 0.1f;
    if (magnitude < threshold)
        return 0.0f;
    if (actor->movement_mode == 3 && D_001F4668 - 0.5f < magnitude)
        magnitude = 1.0f;

    scaled_x.x = x * actor->basis_x.x;
    scaled_x.y = x * actor->basis_x.y;
    scaled_x.z = x * actor->basis_x.z;
    scaled_z.x = z * actor->basis_z.x;
    scaled_z.y = z * actor->basis_z.y;
    scaled_z.z = z * actor->basis_z.z;
    vx = scaled_x.x + scaled_z.x;
    vy = scaled_x.y + scaled_z.y;
    vz = scaled_x.z + scaled_z.z;
    out->x = vx;
    out->y = vy;
    out->z = vz;

    projection = (vx * actor->up.x + vy * actor->up.y) + vz * actor->up.z;
    normal.x = projection * actor->up.x;
    vx -= normal.x;
    normal.y = projection * actor->up.y;
    vy -= normal.y;
    normal.z = projection * actor->up.z;
    vz -= normal.z;
    length_squared = (vx * vx + vy * vy) + vz * vz;
    out->x = vx;
    out->y = vy;
    out->z = vz;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / __builtin_sqrtf(length_squared);
        vx = out->x * inverse;
        vy = out->y * inverse;
        vz = out->z * inverse;
        out->x = vx;
        out->z = vz;
        out->y = vy;
    }
    return magnitude;
}
