/* RAC5 role
 * Symbol: func_1A5F60
 * Name: UpdatePsychicGirder
 * Kind: descriptive
 * Subsystem: Moby classes / PsychicGirder
 * Confidence: high
 * Behavior: Per-frame update of a girder that is held and then thrown. In
 *   state 0 it follows its holder and grows to full scale; when the timer ends
 *   func_1A63E8 releases it. In state 1 it flies along its forward vector by
 *   8/15 unit per frame until the timer ends, then it is removed through
 *   func_07CCA0. While it is not in state 2 it tests its collision shapes
 *   against a point on the player, applies damage from the difficulty table on
 *   a hit, and feeds its effect with position and direction.
 * Evidence: The class table names this slot PsychicGirder::update.
 *   func_1A6400 copies the transform of the attached object, D_0023E540 holds
 *   the player transform and actor, and D_0022EE78 is indexed by the value of
 *   func_027B98. The exact meaning of that index and of state 2 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A5F60; one complete USA placement
 */

/* LEVEL_10.REL:0x1A5F60 */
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

static __inline__ void CopyXYZ(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetPoint(Vec4 *dst, float x, float y, float z)
{
    dst->xyz.x = x;
    dst->xyz.y = y;
    dst->xyz.z = z;
    dst->w = 1.0f;
}

static __inline__ void Add(Vec3 *dst, const Vec3 *a, const Vec3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void AddScaled(Vec3 *dst, const Vec3 *a, const Vec3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

static __inline__ Vec4 *GetPosition(Matrix *matrix)
{
    return &matrix->position;
}

static __inline__ void SetScale(Matrix *matrix, float x, float y, float z)
{
    func_124488(&matrix->right.xyz, &matrix->up.xyz, &matrix->forward.xyz, x, y, z);
    matrix->forward.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->right.w = 0.0f;
    SetPoint(GetPosition(matrix), 0.0f, 0.0f, 0.0f);
}

static __inline__ void FollowHolder(Object *object, State *state)
{
    Matrix scaling;

    SetScale(&scaling, state->scale, state->scale, state->scale);
    func_123238(&object->transform, &scaling, &state->basis);
}

static __inline__ void UpdateEffect(Object *object, State *state)
{
    EffectParams params;

    CopyXYZ(&params.position, &object->transform.position.xyz);
    CopyXYZ(&params.right, &object->transform.right.xyz);
    params.scale = 1.0f;
    params.flags = 0;
    func_0ECB38(state->effect, &params, 0);
}

void func_1A5F60(Object *object)
{
    State *state;

    state = object->state;
    object->timer -= 1.0f;
    if (state->attached != 0 && (state->attached->flags & 6))
        state->attached = 0;

    switch (object->mode) {
    case 0:
        state->scale += 1.0f / 15.0f;
        if (state->scale >= 1.0f)
            state->scale = 1.0f;
        func_1A6400(object);
        FollowHolder(object, state);
        if (object->timer <= 0.0f)
            func_1A63E8(object);
        break;
    case 1:
        if (object->timer <= 0.0f) {
            func_07CCA0(object, 1);
            return;
        }
        AddScaled(&object->transform.position.xyz, &object->transform.position.xyz, &object->transform.forward.xyz,
                  8.0f / 15.0f);
        break;
    }

    if (object->mode != 2) {
        {
            ShapeList *list;
            Vec4 center;
            Vec4 hit;
            Vec4 normal;
            float distance;
            Model *model;
            Player *player;
            float damage;

            list = object->model->entries[object->index].collision;
            if (list != 0 && list->shapes != 0) {
                player = &D_0023E540;
                if (player->mode == 1)
                    Add(&center.xyz, &player->transform.position.xyz, &D_0022EE68);
                else
                    Add(&center.xyz, &player->transform.position.xyz, &D_0022EE58);
                if (func_01E720(&distance, &hit, &normal.xyz, &center.xyz, list->shapes, list->count, object, 0.75f)) {
                    hit.w = 1.0f;
                    model = player->actor->model;
                    damage = D_0022EE78[func_027B98()];
                    model->hit(player->actor, 0, 2, &hit, &object->transform.forward.xyz, object,
                               damage);
                }
            }
        }
        UpdateEffect(object, state);
    }
}
