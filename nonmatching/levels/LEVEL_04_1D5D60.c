/* USA LEVEL_04.REL body at 0x1D5D60. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 440 of 516 bytes, 103 differing words.
 * First differing word at +0x0 in the representative placement.
 * Confirm the projection and matrix layout, including the homogeneous component.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Entry Entry;

typedef struct {
    char unknown_00[0xc];
    void (*getTransform)(Entry *entry, float *out);
    float xBound;
    float zBound;
} EntryOps;

typedef struct {
    EntryOps *ops;
} EntryState;

struct Entry {
    float transform[16];
    char unknown_40[0x18];
    EntryState *state;
};

typedef struct {
    char unknown_00[0x47];
    unsigned char entryCount;
} State;

typedef struct {
    char unknown_00[0x54];
    Entry **entries;
    State *state;
} Object;

extern void func_133128(float *out, float *m, float *point, int unused);
extern void func_132058(Vec3 *out, const float *matrix, const Vec3 *point);

void func_1D5D60(Object *obj, Vec3 *point)
{
    State *state = obj->state;
    Entry **entries = obj->entries;
    unsigned int i;

    for (i = 0; i < state->entryCount; ++i) {
        float localTransform[16];
        Entry *entry = entries[i];
        EntryOps *ops = entry->state->ops;
        float *matrix = entry->transform;
        Vec3 local;
        float xShift;
        float zShift;

        if (ops->getTransform != 0) {
            matrix = localTransform;
            ops->getTransform(entry, matrix);
        }
        func_133128(&local.x, matrix, &point->x, 0);
        if (0.0f < local.x) {
            float d = ops->xBound - local.x;
            xShift = 0.0f < d ? d : 0.0f;
        } else {
            float d = -ops->xBound - local.x;
            xShift = d < 0.0f ? d : 0.0f;
        }
        if (0.0f < local.z) {
            float d = ops->zBound - local.z;
            zShift = 0.0f < d ? d : 0.0f;
        } else {
            float d = -ops->zBound - local.z;
            zShift = d < 0.0f ? d : 0.0f;
        }
        if (__builtin_fabsf(xShift) <= 0.00001f || __builtin_fabsf(zShift) <= 0.00001f)
            continue;

        if (__builtin_fabsf(zShift) < __builtin_fabsf(xShift))
            local.z += zShift;
        else
            local.x += xShift;
        func_132058(point, matrix, &local);
    }
}
