/* USA LEVEL_01.REL:0x084708, 388-byte point-in-volume predicate.
 * Pinned cc1 and GNU as first differ at body offset +0x16C.
 * Ps2EeAs with -malign-functions=2 reproduces all 20 body extents
 * in isolated links with placement-local transform controls.
 * Reopen integration after review of the caller contract corrections,
 * the source-specific assembler route, and the separate trailing ranges.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct TriggerVolume {
    char pad00[0x44];
    Mat4 worldToLocal;
    char pad84[4];
    unsigned char shape;
} Volume;

extern void func_125E78(Vec3 *out, const Mat4 *matrix, const Vec3 *point);

int func_084708(const Volume *volume, const float *point)
{
    Vec3 local;

    func_125E78(&local, &volume->worldToLocal, (const Vec3 *)point);
    switch (volume->shape) {
    case 0:
        return -1.0f <= local.x && local.x <= 1.0f
            && -1.0f <= local.y && local.y <= 1.0f
            && -1.0f <= local.z && local.z <= 1.0f;
    case 1:
        return local.x * local.x + local.y * local.y + local.z * local.z <= 1.0f;
    case 2:
        return -1.0f <= local.y && local.y <= 1.0f
            && local.x * local.x + local.z * local.z <= 1.0f;
    }
    return 0;
}
