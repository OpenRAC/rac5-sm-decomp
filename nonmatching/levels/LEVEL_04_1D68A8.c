/* USA LEVEL_04.REL body at 0x1D68A8. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 564 of 568 bytes, 111 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover vector aliasing, normalization temporaries and sqrtf placement.
 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[0x60];
    float edgeScale;
} Bounds;

typedef struct {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3c[0x18];
    Bounds *bounds;
} Object;

typedef struct {
    char unknown_00[0x14];
    float radius;
} Probe;

typedef struct {
    Vec2 normal;
    Vec2 offset;
} Edge;

extern const Edge D_00243848[4];
extern float sqrtf(float);

int func_1D68A8(Object *object, float *depth, Vec2 *direction, const Object *other,
                 const Probe *probe)
{
    float scale = object->bounds->edgeScale;
    Vec2 delta;
    float threshold;
    unsigned int i;
    int found = 0;

    delta.x = other->position.x - object->position.x;
    delta.z = other->position.z - object->position.z;
    threshold = scale * 0.8660254f - probe->radius;
    if (threshold < __builtin_fabsf(delta.z)) {
        direction->x = 0.0f;
        direction->z = direction->x < delta.z ? 1.0f : -1.0f;
        *depth = __builtin_fabsf(delta.z) - threshold;
        found = 1;
    }

    for (i = 0; i < 4; ++i) {
        const Edge *edge = &D_00243848[i];
        Vec2 origin;
        Vec2 offset;
        float penetration;

        origin.x = scale * edge->offset.x + edge->normal.x * probe->radius;
        origin.z = scale * edge->offset.z + edge->normal.z * probe->radius;
        offset.x = delta.x - origin.x;
        offset.z = delta.z - origin.z;
        penetration = offset.x * edge->normal.x + offset.z * edge->normal.z;
        if (penetration < 0.0f) {
            if (found) {
                float newDepth = -penetration;
                float norm;
                direction->x *= *depth;
                direction->z *= *depth;
                direction->x += edge->normal.x * newDepth;
                direction->z += edge->normal.z * newDepth;
                norm = direction->x * direction->x + direction->z * direction->z;
                if (norm < 0.0000002384185791015625f) {
                    norm = 0.0f;
                } else {
                    float inv;
                    norm = sqrtf(norm);
                    inv = 1.0f / norm;
                    direction->x *= inv;
                    direction->z *= inv;
                }
                *depth = norm;
                return 1;
            }
            direction->x = edge->normal.x;
            direction->z = edge->normal.z;
            *depth = -penetration;
            found = 1;
        }
    }
    return found;
}
