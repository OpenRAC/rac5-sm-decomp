/* Rykan V, pinned: 928/908 bytes, first difference +0x0.
 * Resolve the stack layout of the four collision results and the sqrtf guard before changing the vector expressions.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} Actor;

typedef struct {
    void *controller;
    Actor *first;
    Actor *second;
} ActorPair;

typedef struct {
    unsigned char pad00[0x58];
    ActorPair *pair;
} Object;

extern void *D_0021BD5C;
extern Vec3 D_0022CDF8;
extern char *func_1611B0(char *object);
extern int func_11A1D8(float *depth, Vec3 *point, Vec3 *normal,
                       unsigned int *surface, Vec3 *center, void *context, int flags, float radius);
extern float sqrtf(float);

void func_036C10(Object *object)
{
    ActorPair *pair = object->pair;
    const Vec3 *first = (const Vec3 *)func_1611B0((char *)pair->first);
    const Vec3 *second = (const Vec3 *)func_1611B0((char *)pair->second);
    Vec3 center;
    Vec3 point;
    Vec3 normal;
    Vec3 correction;
    unsigned int surface;
    float depth;

    center.x = (first->x + second->x) * 0.5f;
    center.y = (first->y + second->y) * 0.5f;
    center.z = (first->z + second->z) * 0.5f;
    if (!func_11A1D8(&depth, &point, &normal, &surface, &center, D_0021BD5C, 0, 0.5f))
        return;

    correction.x = D_0022CDF8.x;
    correction.y = D_0022CDF8.y;
    correction.z = D_0022CDF8.z;

    if (0.9f <= normal.y && depth <= 0.18f) {
        correction.x = 0.0f;
        correction.y = (point.y - center.y) + 0.18f;
        correction.z = 0.0f;
    } else if (normal.y < 0.9f) {
        Vec3 offset;
        float squared;
        offset.x = point.x - center.x;
        offset.y = point.y - center.y;
        offset.z = point.z - center.z;
        squared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
        if (1.0000001111620804e-6f < squared) {
            if (offset.x * normal.x + offset.y * normal.y + offset.z * normal.z < 0.0f) {
                float scale = 1.0f - 0.5f / sqrtf(squared);
                correction.x = offset.x * scale;
                correction.y = offset.y * scale;
                correction.z = offset.z * scale;
            } else {
                Vec3 unit = offset;
                if (!(squared < 2.384185791015625e-7f)) {
                    float scale = 1.0f / sqrtf(squared);
                    unit.x *= scale;
                    unit.y *= scale;
                    unit.z *= scale;
                }
                correction.x = offset.x + unit.x * 0.5f;
                correction.y = offset.y + unit.y * 0.5f;
                correction.z = offset.z + unit.z * 0.5f;
            }
        } else {
            correction.x = normal.x * 0.5f;
            correction.y = normal.y * 0.5f;
            correction.z = normal.z * 0.5f;
        }
    }

    pair->first->position.x += correction.x;
    pair->first->position.y += correction.y;
    pair->first->position.z += correction.z;
    pair->second->position.x += correction.x;
    pair->second->position.y += correction.y;
    pair->second->position.z += correction.z;
}
