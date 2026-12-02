/* USA LEVEL_01.REL:1C5798. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 908 of 1012 bytes, 233 differing words. First byte at +0x4.
 * Reopen when the parent/basis ownership and whether the matrix work was
 * inlined can be anchored in another caller.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad_00[0x3c];
    unsigned int flags;
} Attributes;

typedef struct {
    char pad_00[0x10];
    Attributes *attributes;
} ObjectClass;

typedef struct Object Object;
typedef struct {
    unsigned int key;
    char pad_04[0x20];
    Object *parent;
    Vec3 parent_basis[4];
    Vec3 relative_basis[4];
} Effect;

struct Object {
    Vec4 axis[3];
    Vec4 position;
    ObjectClass *class;
    char pad_44[0x14];
    Effect *effect;
};

typedef struct {
    char pad_00[0x24];
    unsigned int tag;
    char pad_28[0x1c];
} Class;
typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} ClassRegistry;

extern const Vec3 D_00217E88;
extern ClassRegistry *D_00206D90;
extern Object *func_07C558(Class *class, unsigned int key, const Vec4 *matrix, int flags);
extern void func_123BA8(Vec3 *out, const Vec4 *matrix);
extern void func_126890(Vec4 *out, const Vec4 *matrix, int mode);
extern void func_128118(Vec3 *out, const Vec4 *matrix, const Vec4 *inverse);
extern float sqrtf(float value);
extern float sinf(float angle);
extern float cosf(float angle);
extern int rand(void);

static __inline__ float length_squared(const Vec4 *vector)
{
    return vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
}

Object *func_1C5798(unsigned int key, const Vec3 *position, Object *parent)
{
    Vec4 basis[4];
    Vec4 inverse_matrix[4];
    float turn = (float)rand() * 0x1p-31f;
    float angle = (turn + turn) * 3.1415927f;
    float squared;
    ClassRegistry *registry;
    Class *entry = 0;
    Object *object;
    Effect *effect;
    unsigned int i;

    basis[2].x = cosf(angle);
    basis[2].z = sinf(angle);
    basis[2].y = 0.0f;
    basis[0].x = D_00217E88.y * basis[2].z - D_00217E88.z * basis[2].y;
    basis[0].y = D_00217E88.z * basis[2].x - D_00217E88.x * basis[2].z;
    basis[0].z = D_00217E88.x * basis[2].y - D_00217E88.y * basis[2].x;
    squared = length_squared(&basis[0]);
    if (!(squared < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(squared);
        basis[0].x *= inverse;
        basis[0].z *= inverse;
        basis[0].y *= inverse;
    }
    basis[3].z = position->z;
    basis[3].y = position->y;
    basis[3].x = position->x;
    basis[1].x = basis[2].y * basis[0].z - basis[2].z * basis[0].y;
    basis[1].y = basis[2].z * basis[0].x - basis[2].x * basis[0].z;
    basis[1].z = basis[2].x * basis[0].y - basis[2].y * basis[0].x;
    basis[3].w = 1.0f;
    basis[0].w = 0.0f;
    basis[1].w = 0.0f;
    basis[2].w = 0.0f;

    registry = D_00206D90;
    for (i = 0; i < registry->count; ++i) {
        if (registry->classes[i].tag == 0xd0f68f21u) {
            entry = &registry->classes[i];
            break;
        }
    }
    if (entry == 0)
        return 0;
    object = func_07C558(entry, 0xd0f68f21u, basis, 0xff);
    if (object == 0)
        return 0;

    effect = object->effect;
    effect->key = key;
    if (parent != 0 && (parent->class->attributes->flags & 8u) != 0 &&
        __builtin_fabsf(length_squared(&parent->axis[0]) - 1.0f) <= 1.0e-5f &&
        __builtin_fabsf(length_squared(&parent->axis[1]) - 1.0f) <= 1.0e-5f &&
        __builtin_fabsf(length_squared(&parent->axis[2]) - 1.0f) <= 1.0e-5f) {
        effect->parent = parent;
        func_123BA8(effect->parent_basis, parent->axis);
        func_126890(inverse_matrix, effect->parent->axis, 0);
        func_128118(effect->relative_basis, object->axis, inverse_matrix);
    } else {
        effect->parent = 0;
    }
    return object;
}
