/* Local USA REL link with pinned emits 1008 of 1036 bytes.
 * The first difference is +0x8.
 * Revisit the endpoint tangent and three normalization temporaries.
 */
/* Chooses a path vertex and realigns the actor while preserving its basis scale. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char pad00[0x18];
    Vec3 tangent;
} ActorState;

typedef struct {
    Vec4 right, up, forward, translation;
    char pad40[0x18];
    ActorState *state;
} Actor;

typedef struct {
    char pad00[4];
    Vec4 *vertices;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
} PathRef;

extern float sqrtf(float);
extern int rand(void);
extern const Vec3 D_00206D88;

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length2);
        v->x = v->x * scale;
        v->z = v->z * scale;
        v->y = v->y * scale;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

void func_18BDB0(Actor *obj, PathRef *ref)
{
    Path *path = ref->path;
    int count = path->count;
    ActorState *state = obj->state;
    int index = count != 0 ? rand() % count : 0;
    int last = index == (int)path->count - 1;
    Vec4 *current = &path->vertices[index];
    Vec4 *neighbor = &path->vertices[index + (last ? -1 : 1)];
    Vec3 *right = &obj->right.xyz;
    Vec3 *forward = &obj->forward.xyz;
    float scale;

    obj->translation.xyz.x = current->xyz.x;
    obj->translation.xyz.y = current->xyz.y;
    obj->translation.xyz.z = current->xyz.z;
    scale = sqrtf(forward->x * forward->x + forward->y * forward->y + forward->z * forward->z);

    if (last) {
        right->x = neighbor->xyz.x - current->xyz.x;
        right->y = neighbor->xyz.y - current->xyz.y;
        right->z = neighbor->xyz.z - current->xyz.z;
    } else {
        right->x = current->xyz.x - neighbor->xyz.x;
        right->y = current->xyz.y - neighbor->xyz.y;
        right->z = current->xyz.z - neighbor->xyz.z;
    }
    Normalize(right);
    Cross(forward, right, &D_00206D88);
    Normalize(forward);
    Cross(&obj->up.xyz, forward, right);

    if (last) {
        state->tangent.x = right->x;
        state->tangent.y = right->y;
        state->tangent.z = right->z;
    } else {
        state->tangent.x = -right->x;
        state->tangent.y = -right->y;
        state->tangent.z = -right->z;
    }
    Scale(right, scale);
    Scale(&obj->up.xyz, scale);
    Scale(forward, scale);
}
