/* USA LEVEL_01.REL:1D6C20. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 1048 of 1144 bytes, 247 differing words. First byte at +0x28.
 * Reopen when the collision hit record and effect packet can be reconciled with
 * the 020CE0 and 1E0338 consumers across modules.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char reserved[0x3C];
    unsigned int flags;
} SurfaceType;

typedef struct {
    char reserved00[0x10];
    SurfaceType *type;
    char reserved14[0x2B];
    unsigned char category;
} ObjectClass;

typedef struct {
    float transform[16];
    ObjectClass *class_data;
    char reserved44[0x20];
    unsigned int flags;
} Object;

typedef struct {
    Vec3 normal;
    unsigned int surface;
    Object *object;
    int kind;
    char reserved18[8];
} Hit;

typedef struct {
    unsigned int material;
    unsigned int color;
    const Vec3 *position;
    const Vec3 *right;
    const Vec3 *up;
    Object *parent;
    float fade_start;
    float fade_offset;
    float fade_limit;
    float expire;
} Effect;

extern Vec3 D_00217E88;
extern Vec3 D_00217E98;
extern int func_020CE0(float, float *, Hit *, const Vec3 *, const Vec3 *, int, int, int);
extern void func_126A00(float *, float *);
extern void func_125FE0(Vec3 *, const float *, const Vec3 *);
extern void func_125C08(Vec3 *, const float *, const Vec3 *);
extern void func_1E0338(void *, const Effect *, int, float, float);
extern int rand(void);
extern float sqrtf(float);
extern float fabsf(float);

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float length_sq(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_1D6C20(void *owner, const Vec3 *start, const Vec3 *normal,
                 unsigned int material, unsigned int color)
{
    Hit hit;
    Vec3 origin, direction, point, up, right;
    Effect effect;
    float inverse[12];
    float distance, value;
    unsigned char category;
    unsigned int flags;

    origin.x = start->x + normal->x * 0.3f;
    origin.y = start->y + normal->y * 0.3f;
    origin.z = start->z + normal->z * 0.3f;
    direction.x = -normal->x;
    direction.y = -normal->y;
    direction.z = -normal->z;
    distance = 50.0f;
    hit.kind = 0;
    if (!func_020CE0(10.0f, &distance, &hit, &origin, &direction, 0x28, 0, 0) || hit.kind == 0)
        return;
    if (hit.kind == 2) {
        category = hit.object->class_data->category;
        if (category != 5 && category != 4 && category != 6)
            return;
    }

    cross(&up, &D_00217E98, &hit.normal);
    value = distance - 0.02f;
    point.x = origin.x + direction.x * value;
    point.y = origin.y + direction.y * value;
    point.z = origin.z + direction.z * value;
    if (fabsf(length_sq(&up)) <= 0.00001f)
        cross(&up, &D_00217E88, &hit.normal);
    value = length_sq(&up);
    if (value >= 0x1p-22f) {
        value = 1.0f / sqrtf(value);
        up.x *= value;
        up.z *= value;
        up.y *= value;
    }
    cross(&right, &hit.normal, &up);

    effect.material = material;
    effect.color = color;
    effect.position = &point;
    effect.right = &right;
    effect.up = &up;
    effect.fade_start = 0.0f;
    effect.fade_limit = 32768.0f;
    if (rand() >> 30) {
        effect.fade_offset = 0.0f;
        effect.expire = 16384.0f;
    } else {
        effect.fade_offset = 16384.0f;
        effect.expire = 32768.0f;
    }

    effect.parent = 0;
    if (hit.kind == 2) {
        flags = hit.object->class_data->type->flags;
        if ((flags & 0x10) && (hit.object->flags & 0x2F) == 1 && (flags & 0x22) == 0) {
            func_126A00(inverse, hit.object->transform);
            func_125FE0(&point, inverse, &point);
            func_125C08(&right, inverse, &right);
            func_125C08(&up, inverse, &up);
            effect.parent = hit.object;
        }
    }
    func_1E0338(owner, &effect, 1, 0.0f, 0.0f);
}
