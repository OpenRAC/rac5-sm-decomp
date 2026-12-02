/* USA LEVEL_10.REL at 0x1C7148. pinned linked 1024/1092 bytes.
 * 270 differing words. First difference +0x00.
 * Check the scale-table producer and recover the floating-point schedule around path normalization.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { char data[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    void *shapes[3];
    char pad18[0x1C];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;
static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int mask = (flags & 0x1420) | 1;

    if (entry->shapes[0] != 0)
        mask |= 0x80;
    if (entry->shapes[1] != 0)
        mask |= 0x100;
    if (entry->shapes[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if (flags & 8)
        mask |= 0x400;
    return mask;
}

typedef struct Object Object;
typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;
typedef struct {
    Object *parent;
    Path *path;
    Object *triggers[2];
    void *condition;
} Params;
typedef struct {
    char pad00[0xDC];
    void (*update)(Object *object);
} Callbacks;
typedef struct { Vec4 right, up, forward, position; } Matrix;
typedef struct {
    unsigned short index;
    unsigned char kind, region;
    Object *target;
    Vec3 low, high;
    unsigned char target_region;
    char pad21;
    unsigned short flags;
    int field24;
    Matrix scaled, inverse;
    char padA8[4];
    unsigned char fieldAC;
    char padAD[0xB];
    float direction_x, direction_z, length;
} State;
struct Object {
    Matrix transform;
    Model *model;
    unsigned char index, mode;
    char pad46[2];
    Callbacks *callbacks;
    char pad4C[8];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int state_flags;
};
typedef struct {
    char pad00[0x45];
    unsigned char count;
    char pad46[0xE];
    int **states;
} Group;

extern Region D_00238AF8[];
extern const Vec3 D_00220E08;
extern const Vec3 D_002329E8;
extern float sqrtf(float x);
extern void func_16D060(Object *parent, Object *item, void (*update)(Object *));
extern void func_1C7DE8(Object *object);
extern void func_1C80F8(Object *object);
extern void func_125190(Vec3 *right, Vec3 *up, Vec3 *forward, const Vec3 *axis);
extern void func_013190(State *state, Object *object, int mode, int flags);
extern int func_1224C0(Matrix *out, Matrix *input);
extern void func_0955E0(Region *region, State *state, Vec4 *lo, Vec4 *hi,
                       unsigned int flags);
extern void func_1C7EC0(Object *object, int mode);

static __inline__ void Scale(Vec3 *out, const Vec3 *input, float amount)
{
    out->x = input->x * amount;
    out->y = input->y * amount;
    out->z = input->z * amount;
}

static __inline__ void Add(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->x + right->x;
    out->y = left->y + right->y;
    out->z = left->z + right->z;
}

int func_1C7148(Object *object)
{
    Params *params = object->params;
    State *state = object->state;
    Path *path;
    Group *group;
    Object *target;
    Vec4 lo, hi;
    unsigned int region, mask;

    if (params->parent == 0 || params->condition == 0)
        return 0;
    if (params->triggers[0] != 0)
        func_16D060(params->triggers[0], object, func_1C7DE8);
    if (params->triggers[1] != 0)
        func_16D060(params->triggers[1], object, func_1C7DE8);

    path = params->path;
    if (path != 0) {
        Vec4 *points;
        float length, inverse;
        if (path->count != 2)
            return 0;

        points = path->points;
        object->transform.position.xyz.x = points[0].xyz.x;
        object->transform.position.xyz.y = points[0].xyz.y;
        object->transform.position.xyz.z = points[0].xyz.z;
        points = path->points;
        state->direction_x = points[1].xyz.x - points[0].xyz.x;
        state->direction_z = points[1].xyz.z - points[0].xyz.z;
        length = sqrtf(state->direction_x * state->direction_x +
                       state->direction_z * state->direction_z);
        inverse = 1.0f / length;
        state->direction_x *= inverse;
        state->direction_z *= inverse;
        state->length = length;
        object->transform.forward.xyz.x = state->direction_x;
        object->transform.forward.xyz.z = state->direction_z;
        object->transform.forward.xyz.y = 0.0f;
        func_125190(&object->transform.right.xyz, &object->transform.up.xyz,
                    &object->transform.forward.xyz, &D_00220E08);
        func_013190(state, object, 1, 0x10);
    } else {
        func_013190(state, object, 2, 0x10);
    }

    object->callbacks->update = func_1C80F8;
    state->fieldAC = 0;
    state->scaled.position.w = 1.0f;
    state->scaled.right.w = 0.0f;
    state->scaled.up.w = 0.0f;
    state->scaled.forward.w = 0.0f;
    Scale(&state->scaled.right.xyz, &object->transform.right.xyz, D_002329E8.x);
    Scale(&state->scaled.up.xyz, &object->transform.up.xyz, D_002329E8.y);
    Scale(&state->scaled.forward.xyz, &object->transform.forward.xyz, D_002329E8.z);
    state->scaled.position = object->transform.position;
    func_1224C0(&state->inverse, &state->scaled);

    group = (Group *)params->parent;
    group->states[group->count] = &state->field24;
    ++group->count;
    object->flags = (object->flags & ~0x30u) | 0x400;
    object->state_flags = (object->state_flags & 0xFFF0FFFFu) | 0x20000;

    target = state->target;
    Add(&lo.xyz, &state->low, &target->transform.position.xyz);
    Add(&hi.xyz, &state->high, &target->transform.position.xyz);
    mask = ProxyFlags(target->model, target->index, target->flags);
    region = state->target_region;
    state->region = region;
    func_0955E0(&D_00238AF8[region], state, &lo, &hi, mask | state->flags);
    object->mode = 255;
    func_1C7EC0(object, 0);
    return 1;
}
