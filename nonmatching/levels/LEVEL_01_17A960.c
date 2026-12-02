/*
 * USA LEVEL_01:0x17A960. Scales the three object axes, then refreshes the
 * spatial entry from the attached object's bounds.
 *
 * The LEVEL_01 trial links 824 of 820 bytes. The first difference is +0x0C.
 * Recheck the early saved-register order and the unlink and pool selection.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct SpatialNode {
    struct SpatialNode *next;
    unsigned char pad04[0x0B];
    unsigned char poolIndex;
    void *boundsSource;
    struct SpatialNode **back;
} SpatialNode;

typedef struct {
    unsigned char pad00[4];
    SpatialNode node;
    float scale;
} State;

typedef struct {
    unsigned char pad00[0x0C];
    int slot0C;
    int slot10;
    int slot14;
    unsigned char pad18[0x1C];
} Record;

typedef struct {
    unsigned char pad00[4];
    Record *records;
    unsigned char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct {
    Vec4 axisX;
    Vec4 axisY;
    Vec4 axisZ;
    Vec4 position;
    Class *type;
    unsigned char recordIndex;
    unsigned char pad45[0x13];
    State *state;
    unsigned char pad5C[8];
    unsigned int flags;
} Object;

extern unsigned char D_0022F6F8[];
extern float sqrtf(float value);
extern int func_081D90(void *lo, void *hi, void *source);
extern void func_095570(void *pool, SpatialNode *node, float *lo, float *hi,
                        unsigned int flags);

static __inline__ void scaleAxis(Vec4 *axis, const State *state)
{
    float squared;
    float scale;
    float factor;

    scale = state->scale;
    squared = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
    if (!(squared < 2.384185791015625e-7f)) {
        factor = scale / sqrtf(squared);
        axis->x *= factor;
        axis->y *= factor;
        axis->z *= factor;
    }
}

static __inline__ void unlinkNode(SpatialNode *node)
{
    if (node->back != 0) {
        *node->back = node->next;
        if (node->next != 0) {
            node->next->back = node->back;
        }
        node->back = 0;
    }
}

void func_17A960(Object *object)
{
    State *state = object->state;
    const Record *record;
    unsigned int flags;
    float lo[4], hi[4];
    int poolIndex;

    scaleAxis(&object->axisZ, state);
    scaleAxis(&object->axisY, state);
    scaleAxis(&object->axisX, state);
    record = &object->type->records[object->recordIndex];
    flags = (object->flags & 0x1420) | 1;
    if (record->slot0C != 0) {
        flags |= 0x80;
    }
    if (record->slot10 != 0) {
        flags |= 0x100;
    }
    if (record->slot14 != 0) {
        flags |= 0x200;
    }
    if (object->type->kind == 1) {
        flags |= 0x800;
    }
    if (object->flags & 8) {
        flags |= 0x400;
    }

    if (func_081D90(lo, hi, state->node.boundsSource)) {
        poolIndex = 8.0f < hi[0] - lo[0] || 8.0f < hi[2] - lo[2];
        unlinkNode(&state->node);
        state->node.poolIndex = poolIndex;
        func_095570(D_0022F6F8 + poolIndex * 0x68, &state->node, lo, hi, flags);
    } else {
        unlinkNode(&state->node);
    }
}
