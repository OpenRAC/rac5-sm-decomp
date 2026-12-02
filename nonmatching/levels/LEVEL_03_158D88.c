/* CrateAmmoSpawned update in USA LEVEL_03.REL:0x158D88.
 * Pinned GCC / GNU EE trial as, -quiet -O2 -G0: 700 bytes linked,
 * 93 differing words starting at +0xf8. Reopen with a mode-3 height
 * update and bounds calculation that preserve the
 * observed value lifetimes and component order.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct PoolEntry PoolEntry;
typedef struct CrateObject CrateObject;
typedef struct CrateNode CrateNode;

typedef struct {
    char pad00[0x0c];
    void *lod0;
    void *lod1;
    void *lod2;
    char pad18[0x1c];
} ModelEntry;

typedef struct {
    char pad00[4];
    const ModelEntry *models;
    char pad08[0x37];
    unsigned char extraFlags;
} ModelGroup;

typedef struct {
    CrateObject *spawned;
} CrateState;

struct CrateNode {
    CrateNode *previous;
    char pad04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char pool;
    CrateObject *owner;
    CrateNode *next;
};

struct CrateObject {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    const ModelGroup *modelGroup;
    unsigned char modelIndex;
    unsigned char mode;
    char pad46[0x0e];
    CrateState *state;
    CrateNode *node;
    char pad5c[8];
    unsigned int flags;
};

extern const Vec3 D_00244E68;
extern PoolEntry D_0024A578;

extern CrateObject *func_1DB238(CrateObject *object);
extern int func_0140D0(const Vec4 *position, float *out, int a2, int a3,
                       int a4, float height);
extern void func_1DB8E8(CrateObject *object, float *distance);
extern void func_1DBA08(CrateObject *object);
extern void func_119550(Vec4 *extents, const Vec3 *size, const Vec4 *right,
                        const Vec4 *up, const Vec4 *forward);
extern void func_0951A0(PoolEntry *pool, CrateNode *node, const Vec4 *lower,
                        const Vec4 *upper, unsigned int flags);

static __inline__ void scale_add(Vec4 *out, const Vec4 *position,
                                 const Vec4 *axis, float scale)
{
    out->x = position->x + axis->x * scale;
    out->y = position->y + axis->y * scale;
    out->z = position->z + axis->z * scale;
}

static __inline__ void bounds(Vec4 *lower, Vec4 *upper, const Vec4 *center,
                               const Vec4 *extents)
{
    upper->x = center->x + extents->x;
    lower->x = center->x - extents->x;
    upper->y = center->y + extents->y;
    lower->y = center->y - extents->y;
    upper->z = center->z + extents->z;
    lower->z = center->z - extents->z;
}

void func_158D88(CrateObject *object)
{
    CrateState *state = object->state;
    CrateNode *node = object->node;
    unsigned int mode = object->mode;
    CrateObject *spawned = state->spawned;

    if (mode == 0) {
        state->spawned = func_1DB238(object);
        node->flags |= 8;
        if (state->spawned == 0 && !func_0140D0(&object->position, 0, 1, 0x39, 0, 0.2f)) {
            object->mode = 3;
        } else {
            object->mode = 1;
        }
        node->flags &= ~8;
    } else if (mode == 1) {
        if (spawned != 0) {
            if (spawned->flags & 6) {
                state->spawned = 0;
                object->mode = 3;
            } else if (spawned->mode == 3) {
                object->mode = spawned->mode;
            }
        }
    } else if (mode == 3) {
        Vec4 lower;
        Vec4 upper;
        Vec4 extents;
        Vec4 center;
        const ModelGroup *group;
        const ModelEntry *model;
        unsigned int flags;

        if (spawned == 0) {
            func_1DB8E8(object, 0);
        } else if (!(spawned->flags & 1)) {
            state->spawned = 0;
        } else {
            unsigned int spawnedMode = spawned->mode;
            float spawnedY = spawned->position.y;

            if (spawnedMode != 3) {
                object->mode = 1;
                object->position.y = spawnedY + 1.0f;
                func_1DBA08(object);
            } else {
                object->position.y = spawnedY + 1.0f;
            }
        }

        if (node->next != 0) {
            node->next->previous = node->previous;
            if (node->previous != 0)
                node->previous->next = node->next;
            node->next = 0;
        }

        func_119550(&extents, &D_00244E68, &object->right, &object->up, &object->forward);
        scale_add(&center, &object->position, &object->up, -0.5f);
        bounds(&lower, &upper, &center, &extents);

        group = object->modelGroup;
        model = &group->models[object->modelIndex];
        flags = (object->flags & 0x1420) | 1;
        if (model->lod0 != 0)
            flags |= 0x80;
        if (model->lod1 != 0)
            flags |= 0x100;
        if (model->lod2 != 0)
            flags |= 0x200;
        if (group->extraFlags == 1)
            flags |= 0x800;
        if (object->flags & 8)
            flags |= 0x400;
        node->pool = 0;
        func_0951A0(&D_0024A578, node, &lower, &upper, flags);
    }
}
