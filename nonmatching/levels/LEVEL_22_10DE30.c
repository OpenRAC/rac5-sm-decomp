/* USA LEVEL_22.REL:0x10DE30.
 * 1200 bytes in both LEVEL_22 and LEVEL_23. Pinned route emits 1216 bytes.
 * Both ordinary links differ at 277 words beginning at entry. Reopen with
 * reviewed helper bindings, timer lifetime and the shared matrix/bounds scratch.
 */
typedef struct Barrier Barrier;
typedef struct Node Node;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis;
    float w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int collision_a, collision_b, collision_c;
    char pad18[8];
    unsigned int id;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    char pad00[0x34];
    Vec3 position;
} Marker;

typedef union {
    unsigned int offset;
    Marker *address;
} MarkerReference;

typedef struct {
    MarkerReference start, end;
    float rise_fraction[2], fall_fraction[2], duration[2];
    float wait[2], rotation_period[2], phase;
    unsigned char channel_mask;
} Params;

struct Node {
    Node *next;
    char pad04[0xA];
    unsigned char kind, pool;
    Barrier *owner;
    Node **previous;
};

typedef struct {
    Vec3 origin, start, direction;
    Node node;
    float scale[2], rise_rate[2], fall_rate[2], rise_area[2], fall_area[2];
    float timer;
    unsigned char has_end, has_start, pad6A, phase;
} State;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

struct Barrier {
    Matrix matrix;
    Model *model;
    unsigned char index, mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char bytes[0x68];
} Pool;

extern Pool D_001812F8[2];
extern Vec3 D_001752D8;
extern void func_10E2E0(Barrier *object, unsigned char previous, unsigned char mode);
extern void func_10E580(Barrier *object);
extern void func_0FCF78(Matrix *out, Vec3 *direction, float angle);
extern void func_0FD6F8(Matrix *out, const Matrix *left, const Matrix *right);
extern int func_0742F0(Vec4 *lo, Vec4 *hi, Barrier *object);
extern void func_086340(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ void unlink_node(Node *node)
{
    if (node->previous != 0) {
        *node->previous = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void interpolate(Vec3 *out, const Vec3 *from, const Vec3 *to, float fraction)
{
    float rest = 1.0f - fraction;

    out->x = from->x * rest + to->x * fraction;
    out->y = from->y * rest + to->y * fraction;
    out->z = from->z * rest + to->z * fraction;
}

void func_10DE30(Barrier *object)
{
    State *state = object->state;
    Params *params = object->params;
    Vec3 *position = &object->matrix.position.axis;
    union {
        Matrix rotation;
        struct { Vec4 lo, hi; } bounds;
    } scratch;
    int moved = 0;
    float tick = 1.0f / 30.0f;
    float timer = state->timer + tick;

    state->timer = timer;
    if (object->mode == 1) {
        if (state->has_start && params->wait[state->phase] <= timer)
            func_10E2E0(object, 1, 2);
    } else if (object->mode == 2) {
        unsigned int i = state->phase;
        float duration = params->duration[i];

        if (timer < duration) {
            float normalized = timer / duration;
            float ramp = state->start.z;
            float distance;

            if (normalized < ramp) {
                distance = ((state->rise_rate[i] * 0.5f) * timer) * timer;
            } else if (normalized < 1.0f - params->fall_fraction[i]) {
                distance = (timer - ramp * duration) * state->scale[i] + state->rise_area[i];
            } else {
                float elapsed = timer - (1.0f - params->fall_fraction[i]) * duration;
                distance = elapsed * (state->scale[i] + (state->fall_rate[i] * 0.5f) * elapsed)
                           + (1.0f - state->fall_area[i]);
            }
            if (state->phase == 0)
                interpolate(position, &state->origin, &state->start, distance);
            else
                interpolate(position, &state->start, &state->origin, distance);
        } else {
            *position = i ? state->origin : state->start;
            func_10E2E0(object, object->mode, 1);
            if (object->model->entries[object->index].id == 0x7808F395u)
                func_10E580(object);
        }
        moved = 1;
    } else {
        state->timer = 0.0f;
    }

    if (state->has_end) {
        Vec3 saved;

        func_0FCF78(&scratch.rotation, &state->direction, tick / params->rotation_period[state->phase]);
        saved = *position;
        *position = D_001752D8;
        func_0FD6F8(&object->matrix, &object->matrix, &scratch.rotation);
        *position = saved;
        moved = 1;
    }
    if (moved) {
        ModelEntry *entry = &object->model->entries[object->index];
        Node *node = &state->node;
        unsigned int flags = (object->flags & 0x1420) | 1;

        if (entry->collision_a)
            flags |= 0x80;
        if (entry->collision_b)
            flags |= 0x100;
        if (entry->collision_c)
            flags |= 0x200;
        if (object->model->mode == 1)
            flags |= 0x800;
        if (object->flags & 8)
            flags |= 0x400;
        if (func_0742F0(&scratch.bounds.lo, &scratch.bounds.hi, node->owner)) {
            int pool = scratch.bounds.hi.axis.x - scratch.bounds.lo.axis.x > 8.0f ||
                       scratch.bounds.hi.axis.z - scratch.bounds.lo.axis.z > 8.0f;
            unlink_node(node);
            node->pool = pool;
            func_086340(&D_001812F8[pool], node, &scratch.bounds.lo, &scratch.bounds.hi, flags);
        } else {
            unlink_node(node);
        }
    }
}
