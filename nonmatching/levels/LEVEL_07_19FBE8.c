/* USA LEVEL_07.REL 0x19FBE8.
 * Profile pinned linked 1292/1424 bytes.
 * 346 differing words, starting at +0x24.
 * Next trial. Measure the original position and transform copies and preserve the
 * ordering of the mode 2 register-or-unlink branches.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Transform;

typedef struct Node Node;
struct Node {
    Node *next;
    char reserved[0xB];
    unsigned char region;
    void *bounds;
    Node **previous_link;
};

typedef struct {
    Node node;
    char reserved18[0xC];
    Vec3 forward;
    Vec3 position;
    char reserved3C[0x4C];
    unsigned char alternate;
} State;

typedef struct {
    char reserved[0xC];
    unsigned int flags80, flags100, flags200;
    char reserved18[0x1C];
} Shape;

typedef struct {
    char reserved[4];
    Shape *shapes;
    char reserved08[0x37];
    unsigned char flags800;
} Class;

typedef struct {
    Transform transform;
    Class *class_data;
    unsigned char variant, mode, counter;
    char reserved47[0x11];
    State *state;
    char reserved5C[8];
    unsigned int flags;
} Actor;

extern Transform D_0022CAC0;
extern Vec3 D_0022CB88, D_00239E58;
extern char D_00244FF8[2][0x68];

extern float sqrtf(float);
extern void func_003970(int, float, int);
extern void func_027830(int, unsigned char, unsigned char);
extern int func_083F28(void *, void *, void *);
extern void func_0973F8(void *, Node *, Vec3 *, Vec3 *, unsigned int);

static inline void refresh_bounds(Actor *actor, State *state)
{
    Class *class_data;
    Shape *shape;
    Vec3 min, max;
    unsigned int flags;
    int found, region;

    class_data = actor->class_data;
    shape = &class_data->shapes[actor->variant];
    flags = (actor->flags & 0x1420u) | 1;
    if (shape->flags80 != 0) {
        flags |= 0x80;
    }
    if (shape->flags100 != 0) {
        flags |= 0x100;
    }
    if (shape->flags200 != 0) {
        flags |= 0x200;
    }
    if (class_data->flags800 == 1) {
        flags |= 0x800;
    }
    if (actor->flags & 8) {
        flags |= 0x400;
    }

    found = func_083F28(&min, &max, state->node.bounds);
    region = found && (max.x - min.x > 8.0f || max.z - min.z > 8.0f);
    if (state->node.previous_link != 0) {
        *state->node.previous_link = state->node.next;
        if (state->node.next != 0) {
            state->node.next->previous_link = state->node.previous_link;
        }
        state->node.previous_link = 0;
    }
    if (found) {
        state->node.region = region;
        func_0973F8(D_00244FF8[region], &state->node, &min, &max, flags);
    }
}

void func_19FBE8(Actor *actor, int mode)
{
    State *state = actor->state;
    Transform *t = &actor->transform;

    if (mode == 1) {
        float length, inverse;

        actor->flags &= ~0x1000u;
        state->alternate = 0;
        t->forward.xyz = state->forward;
        t->position.xyz = state->position;
        t->right.xyz.x = D_0022CB88.y * t->forward.xyz.z - D_0022CB88.z * t->forward.xyz.y;
        t->right.xyz.y = D_0022CB88.z * t->forward.xyz.x - D_0022CB88.x * t->forward.xyz.z;
        t->right.w = 0.0f;
        t->right.xyz.z = D_0022CB88.x * t->forward.xyz.y - D_0022CB88.y * t->forward.xyz.x;
        length = t->right.xyz.x * t->right.xyz.x + t->right.xyz.y * t->right.xyz.y +
                 t->right.xyz.z * t->right.xyz.z;
        if (!(length < 2.384185791015625e-7f)) {
            inverse = 1.0f / sqrtf(length);
            t->right.xyz.x *= inverse;
            t->right.xyz.z *= inverse;
            t->right.xyz.y *= inverse;
        }
        t->up.xyz.x = t->forward.xyz.y * t->right.xyz.z - t->forward.xyz.z * t->right.xyz.y;
        t->up.xyz.y = t->forward.xyz.z * t->right.xyz.x - t->forward.xyz.x * t->right.xyz.z;
        t->up.xyz.z = t->forward.xyz.x * t->right.xyz.y - t->forward.xyz.y * t->right.xyz.x;
        t->up.w = 0.0f;
        refresh_bounds(actor, state);
        func_027830(0x32, 1, 3);
    } else if (mode == 2) {
        actor->flags |= 0x1000u;
        state->alternate = 1;
        actor->counter = 0;
        func_003970(1000, 1.0f, 3);
        t->forward = D_0022CAC0.forward;
        t->right = D_0022CAC0.right;
        t->up = D_0022CAC0.up;
        t->position = D_0022CAC0.position;
        t->position.xyz = D_00239E58;
        t->right.xyz.x = 0.05f;
        t->forward.xyz.z = 0.05f;
        t->up.xyz.y = 0.05f;
        refresh_bounds(actor, state);
    }
    actor->mode = mode;
}
