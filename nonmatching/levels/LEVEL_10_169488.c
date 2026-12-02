/* USA LEVEL_10.REL at 0x169488. pinned linked 920/908 bytes.
 * 215 differing words. First difference at +0x04.
 * Recover case layout from other spawner callbacks and test how the original grouped proxy removal.
 */

typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad00[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    int shape[3];
    char pad18[0x1C];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;
typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char region;
    void *target;
    float *proxy_transform;
    float origin[3];
    float height;
    float raise_rate;
    float lower_rate;
} SpawnState;
typedef struct {
    float transform[16];
    Model *model;
    unsigned char index;
    unsigned char mode;
    char pad46[0x12];
    SpawnState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Spawner;

extern Region D_00238AF8[];
extern void *memset(void *dst, int value, unsigned int size);
extern void func_169818(Spawner *object, unsigned char state);
extern int func_0823F0(Vec4 *lo, Vec4 *hi, void *target);
extern void func_095BC8(Region *region, unsigned int handle);
extern void func_0955E0(Region *region, SpawnState *state,
                       Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int base = flags & 0x1420;
    unsigned int mask = base | 0x81;

    if (entry->shape[0] == 0)
        mask = base | 1;
    if (entry->shape[1] != 0)
        mask |= 0x100;
    if (entry->shape[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if ((flags >> 3) & 1)
        mask |= 0x400;
    return mask | 0x10;
}

static __inline__ void ReleaseProxy(SpawnState *state)
{
    if (state->handle != 0xFFFF) {
        func_095BC8(&D_00238AF8[state->region], state->handle);
        state->handle = 0xFFFF;
    }
}

void func_169488(Spawner *object)
{
    SpawnState *state = object->state;
    float offset[3];
    Vec4 lo, hi;
    unsigned int flags;
    int far;

    switch (object->mode) {
    case 1:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            func_169818(object, 2);
        else
            state->height += state->raise_rate;
        break;
    case 2:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            func_169818(object, 3);
        break;
    case 3:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            func_169818(object, 0);
        else
            state->height -= state->lower_rate;
        break;
    }

    memset(offset, 0, sizeof(offset));
    offset[1] = state->height;
    offset[0] += state->origin[0];
    offset[1] += state->origin[1];
    offset[2] += state->origin[2];
    object->transform[12] = offset[0];
    object->transform[13] = offset[1];
    object->transform[14] = offset[2];

    flags = ProxyFlags(object->model, object->index, object->flags);
    if (func_0823F0(&lo, &hi, state->target)) {
        far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        ReleaseProxy(state);
        state->region = far;
        func_0955E0(&D_00238AF8[far], state, &lo, &hi, flags);
    } else {
        ReleaseProxy(state);
    }
    if (state->proxy_transform != 0)
        CopyTransform(state->proxy_transform, object->transform);
}
