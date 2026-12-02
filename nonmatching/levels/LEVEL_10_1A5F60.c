/* USA LEVEL_10.REL at 0x1A5F60. pinned linked 804/848 bytes.
 * 197 differing words. First difference +0x00.
 * Find a second caller of the damage method and compare the stack lifetimes for the matrix and collision outputs.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, position; } Matrix;
typedef struct Object Object;
typedef struct Shape Shape;
typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;
typedef struct {
    char pad00[0xC];
    ShapeList *collision;
    char pad10[0x24];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x18];
    void (*hit)(Object *target, void *contact, int kind, Vec4 *position,
                const Vec3 *direction, Object *source, float damage);
} Model;
typedef struct {
    Matrix basis;
    char pad40[0xC];
    Object *attached;
    char pad50[4];
    float scale;
    unsigned char effect[0x1C];
} State;
struct Object {
    Matrix transform;
    Model *model;
    unsigned char index, mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};
typedef struct {
    Matrix transform;
    char pad40[0xC0];
    short mode;
    char pad102[0x49A];
    Object *actor;
} Player;
typedef struct {
    Vec3 position, right;
    float scale;
    unsigned int flags;
} EffectParams;

extern Player D_0023E540;
extern Vec3 D_0022EE58, D_0022EE68;
extern float D_0022EE78[];
extern void func_1A6400(Object *object);
extern void func_1A63E8(Object *object);
extern void func_07CCA0(Object *object, int notify);
extern void func_124488(Vec3 *right, Vec3 *up, Vec3 *forward, float x, float y, float z);
extern void func_123238(Matrix *out, Matrix *local, Matrix *parent);
extern int func_01E720(float *distance, Vec4 *hit, Vec3 *normal, const Vec3 *center,
                       Shape *shapes, unsigned int count, Object *object, float probe);
extern int func_027B98(void);
extern void func_0ECB38(void *effect, EffectParams *params, int flags);

void func_1A5F60(Object *object)
{
    State *state = object->state;
    ShapeList *list;
    EffectParams effect;

    object->timer -= 1.0f;
    if (state->attached != 0 && (state->attached->flags & 6))
        state->attached = 0;

    switch (object->mode) {
    case 0: {
        Matrix scaling;
        Matrix *scale = &scaling;
        float size;
        state->scale += 1.0f / 15.0f;
        if (state->scale >= 1.0f)
            state->scale = 1.0f;
        func_1A6400(object);
        size = state->scale;
        func_124488(&scale->right.xyz, &scale->up.xyz, &scale->forward.xyz,
                    size, size, size);
        scale->forward.w = 0.0f;
        scale->up.w = 0.0f;
        scale->right.w = 0.0f;
        scale->position.xyz.x = 0.0f;
        scale->position.w = 1.0f;
        scale->position.xyz.y = 0.0f;
        scale->position.xyz.z = 0.0f;
        func_123238(&object->transform, scale, &state->basis);
        if (object->timer <= 0.0f)
            func_1A63E8(object);
        break;
    }
    case 1:
        if (object->timer <= 0.0f) {
            func_07CCA0(object, 1);
            return;
        }
        object->transform.position.xyz.x += object->transform.forward.xyz.x * (8.0f / 15.0f);
        object->transform.position.xyz.y += object->transform.forward.xyz.y * (8.0f / 15.0f);
        object->transform.position.xyz.z += object->transform.forward.xyz.z * (8.0f / 15.0f);
        break;
    }

    if (object->mode == 2)
        return;
    list = object->model->entries[object->index].collision;
    if (list != 0 && list->shapes != 0) {
        const Vec3 *offset = D_0023E540.mode == 1 ? &D_0022EE68 : &D_0022EE58;
        Vec3 center, normal;
        Vec4 hit;
        float distance;

        center.x = D_0023E540.transform.position.xyz.x + offset->x;
        center.y = D_0023E540.transform.position.xyz.y + offset->y;
        center.z = D_0023E540.transform.position.xyz.z + offset->z;
        if (func_01E720(&distance, &hit,
                        &normal, &center,
                        list->shapes, list->count, object, 0.75f)) {
            Model *model;
            int mode;
            hit.w = 1.0f;
            model = D_0023E540.actor->model;
            mode = func_027B98();
            model->hit(D_0023E540.actor, 0, 2, &hit,
                       &object->transform.forward.xyz, object, D_0022EE78[mode]);
        }
    }

    effect.position = object->transform.position.xyz;
    effect.right = object->transform.right.xyz;
    effect.scale = 1.0f;
    effect.flags = 0;
    func_0ECB38(state->effect, &effect, 0);
}
