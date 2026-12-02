/* USA LEVEL_04.REL body at 0x1E4A18. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 552 of 576 bytes, 142 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the two effect parameter layouts and original vector temporary scope.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side;
    char unknown_0c[4];
    Vec3 up;
    char unknown_1c[4];
    Vec3 forward;
    char unknown_2c[4];
    Vec3 position;
} Object;

typedef struct {
    Vec3 point;
    Vec3 offset;
    Object *owner;
    float lower, upper, height;
    const void *details;
} EffectSetup;

typedef struct {
    float life;
    Vec3 point;
    const void *details;
} Particle;

typedef struct {
    Vec3 forward;
    Vec3 up;
    Vec3 side;
    Vec3 point;
    float shape, size, falloff;
    const void *details;
    float biasX, biasY, biasZ;
} EffectRay;

extern const char D_00244868[];
extern const char D_00222808[];
extern const char D_003B3E40[];
extern int D_002227FC, D_00222800, D_00222804;

extern void func_10B0D0(int effect, EffectSetup *setup, int count, float a, float b);
extern void *func_09A760(char *handle, int index, int extra);
extern void func_10D188(int effect, EffectRay *ray, int count, float a, float b);

void func_1E4A18(Object *object, const Vec3 *point, float strength)
{
    EffectSetup setup;
    EffectRay ray;
    int handle;
    Particle *particle;
    float halfStrength = strength * 0.5f;

    setup.point.x = point->x;
    setup.point.y = point->y;
    setup.point.z = point->z;
    setup.owner = object;
    setup.lower = -0.34f;
    setup.upper = 0.34f;
    setup.height = object->position.y;
    setup.details = D_00244868;
    setup.offset.x = halfStrength * object->forward.x;
    setup.offset.y = halfStrength * object->forward.y;
    setup.offset.z = halfStrength * object->forward.z;
    func_10B0D0(D_002227FC, &setup, 60, 0.0f, 0.0f);

    particle = func_09A760((char *)&handle, D_00222800, 1);
    if (handle != 0) {
        particle->life = 1.0f;
        particle->point = setup.point;
        particle->details = D_00222808;
    }

    ray.side.x = object->side.x;
    ray.side.y = object->side.y;
    ray.side.z = object->side.z;
    ray.up.x = object->up.x;
    ray.up.y = object->up.y;
    ray.up.z = object->up.z;
    ray.forward.x = object->forward.x;
    ray.forward.y = object->forward.y;
    ray.forward.z = object->forward.z;
    ray.point = setup.point;
    ray.shape = 0.9238795f;
    ray.size = 0.3f;
    ray.falloff = 0.5f;
    ray.details = D_003B3E40;
    ray.biasX = 0.0f;
    ray.biasY = 0.0f;
    ray.biasZ = 0.0f;
    func_10D188(D_00222804, &ray, 20, 0.0f, 0.0f);

    ray.side.x = -ray.side.x;
    ray.side.y = -ray.side.y;
    ray.side.z = -ray.side.z;
    func_10D188(D_00222804, &ray, 20, 0.0f, 0.0f);
}
