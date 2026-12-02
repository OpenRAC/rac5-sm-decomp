/* USA LEVEL_04.REL body at 0x1F46A8. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 588 of 644 bytes, 150 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the original normalization and random-sample evaluation expressions.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char unknown_00[0x24];
    unsigned int kind;
} ClassTable;

typedef struct {
    float matrix[12];
    Vec3 position;
    char unknown_3c[4];
    ClassTable *classTable;
} Object;

typedef struct {
    float x, y, z, w;
    float f10, f14, f18, f1c, f20, f24;
} Effect;

extern const Vec3 D_00231818;
extern float sqrtf(float);
extern int rand(void);
extern void func_132A18(float *out, float *source);
extern void func_131D80(Vec3 *out, float *matrix, Vec2 *vector);

void func_1F46A8(Effect *out, Object *source, const Object *target)
{
    Vec2 unit;
    float transform[9];
    Vec3 local;
    float len2;
    const float randScale = 1.0f / 2147483648.0f;

    if (target == 0)
        return;

    unit.x = source->position.x - target->position.x;
    unit.z = source->position.z - target->position.z;
    len2 = unit.x * unit.x + unit.z * unit.z;
    if (len2 < 0.0000002384185791015625f) {
        unit.x = D_00231818.x;
        unit.z = D_00231818.z;
    } else {
        float inv = 1.0f / sqrtf(len2);
        unit.x *= inv;
        unit.z *= inv;
    }

    func_132A18(transform, source->matrix);
    func_131D80(&local, transform, &unit);
    out->x = local.z;
    out->y = 0.0f;
    out->z = -local.x;
    out->w = 1.0f;
    out->f24 = 1.0f / (((float)rand() * randScale) * 8.0f + 22.0f);
    out->f18 = ((float)rand() * randScale) * 0.08726648986339569f + 0.21816615760326385f;
    out->f1c = ((float)rand() * randScale) * 0.10471974313259125f + 0.20943953096866608f;
    out->f14 = 0.0f;
    out->f20 = ((float)rand() * randScale) * 0.418878972530365f + 0.8377581238746643f;
    if (target->classTable->kind == 0x06253A65)
        out->f10 = 1.0f;
}
