/* USA LEVEL_07.REL 0x1A0178.
 * Profile gnu-ee-trial-divpad linked 844/852 bytes.
 * 206 differing words, starting at +0x0.
 * Next trial. Recover the stack lifetime of the transformation records across
 * both normalizations and compare to the earlier sibling setup.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float w;
} PathPoint;

typedef struct {
    char pad04[4];
    PathPoint *points;
    char pad14[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad10[0x10];
    Path *path;
} PathConfig;

typedef struct {
    char pad18[0x18];
    Vec3 target;
    char pad3C[0x18];
    Vec3 offset;
    float progress;
    char pad88[0x3C];
    unsigned char start_at_first;
    unsigned char next_index;
} PathMotion;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
    char pad54[0x14];
    PathConfig *config;
    PathMotion *motion;
    char pad70[0x14];
    float timer;
} Actor;

typedef struct PoseObject PoseObject;
struct Obj;

typedef struct {
    char pad100[0x100];
    unsigned short mode_a, mode_b;
    char pad5AC[0x5AC - 0x104];
    struct Obj *effect;
    PoseObject *pose;
} Sequence;

extern Sequence D_0024AA40;
extern const Vec3 D_0022CB78;
extern const Vec3 D_0022CB88;
extern void func_089EB8(unsigned int value);
extern void func_07ECC0(PoseObject *object, float blend, unsigned int index);
extern void func_188628(struct Obj *object);
extern int func_06B888(char *object);
extern void func_06B748(char *object, int flag);
extern float sqrtf(float);

static inline void copy_vec(Vec3 *out, const Vec3 *input)
{
    out->x = input->x;
    out->y = input->y;
    out->z = input->z;
}

static inline void normalize(Vec3 *v, float length2)
{
    if (!(length2 < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(length2);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

void func_1A0178(Actor *actor)
{
    PathMotion *motion = actor->motion;
    PathConfig *config = actor->config;
    Path *path;
    PathPoint *first;
    PathPoint *next;
    Vec3 *forward = &actor->forward;
    Vec3 *right = &actor->right;
    Vec3 *up = &actor->up;
    float x, y, z;

    actor->timer = 0.0f;
    func_089EB8(0);
    path = config->path;
    if (motion->start_at_first) {
        first = path->points;
        motion->next_index = 1;
        next = first + 1;
    } else {
        next = path->points + path->count - 1;
        motion->next_index = (unsigned char)path->count - 2;
        first = next - 1;
    }

    copy_vec(&motion->offset, &D_0022CB78);
    copy_vec(&actor->position, &first->position);
    forward->x = next->position.x - actor->position.x;
    forward->y = y = next->position.y - actor->position.y;
    forward->z = z = next->position.z - actor->position.z;
    normalize(forward, forward->x * forward->x + y * y + z * z);
    actor->forward_w = 0.0f;

    right->x = x = D_0022CB88.y * forward->z - D_0022CB88.z * forward->y;
    right->y = y = D_0022CB88.z * forward->x - D_0022CB88.x * forward->z;
    z = D_0022CB88.x * forward->y - D_0022CB88.y * forward->x;
    actor->right_w = 0.0f;
    right->z = z;
    normalize(right, x * x + y * y + z * z);

    up->x = forward->y * right->z - forward->z * right->y;
    up->y = forward->z * right->x - forward->x * right->z;
    up->z = forward->x * right->y - forward->y * right->x;
    actor->up_w = 0.0f;
    motion->progress = 0.0f;
    copy_vec(&motion->target, &next->position);
    D_0024AA40.mode_b = 0x52;
    D_0024AA40.mode_a = 0x52;
    func_07ECC0(D_0024AA40.pose, 0.0f, 0);
    func_188628(D_0024AA40.effect);
    if (func_06B888((char *)&D_0024AA40)) {
        func_06B748((char *)&D_0024AA40, 0);
    }
}
