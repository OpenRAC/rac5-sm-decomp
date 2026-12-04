/* USA LEVEL_22.REL:0x10D7B0.
 * 1556 bytes in LEVEL_22 and LEVEL_23, each followed by four zero bytes.
 * The divpad route emits 1500 bytes with 367 differing words at both sites,
 * first at +0x10. Reopen on marker/position lifetime and the phase branch join.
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

struct Barrier {
    Vec4 x, y, z, position;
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

extern unsigned int D_00165D74;
extern Pool D_001812F8[2];
extern int func_1312C8(unsigned int channel_mask);
extern float sqrtf(float squared);
extern void func_10E2E0(Barrier *object, unsigned char previous, unsigned char mode);
extern int func_0742F0(Vec4 *lo, Vec4 *hi, Barrier *object);
extern void func_086340(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ float squared_length(const Vec3 *v)
{
    return (v->x * v->x + v->y * v->y) + v->z * v->z;
}

int func_10D7B0(Barrier *object)
{
    Params *params = object->params;
    State *state = object->state;
    Node *node;
    ModelEntry *entry;
    unsigned int flags;
    Vec4 lo, hi;

    if (!func_1312C8(params->channel_mask)) {
        state->node.previous = 0;
        return -1;
    }
    state->origin = object->position.axis;
    if (params->start.offset != 0) {
        params->start.address = (Marker *)(D_00165D74 + params->start.offset);
        state->has_start = 1;
        state->start = params->start.address->position;
    } else {
        state->has_start = 0;
        state->start = state->origin;
    }
    if (params->end.offset != 0) {
        float square;

        params->end.address = (Marker *)(D_00165D74 + params->end.offset);
        state->has_end = 1;
        state->direction = params->end.address->position;
        state->direction.x -= object->position.axis.x;
        state->direction.y -= object->position.axis.y;
        state->direction.z -= object->position.axis.z;
        square = squared_length(&state->direction);
        if (!(square < 2.384185791015625e-7f)) {
            float inv = 1.0f / sqrtf(square);
            state->direction.x *= inv;
            state->direction.y *= inv;
            state->direction.z *= inv;
        }
    } else {
        state->has_end = 0;
    }

    if (state->has_start) {
        int i;

        state->timer = params->phase;
        if (state->timer < params->wait[1]) {
            state->phase = 1;
            state->timer = params->wait[1] - state->timer;
            func_10E2E0(object, object->mode, 1);
        } else {
            state->timer -= params->wait[1];
            if (state->timer < params->duration[1]) {
                state->phase = 1;
                state->timer = params->duration[1] - state->timer;
                func_10E2E0(object, object->mode, 2);
            } else {
                state->timer -= params->duration[1];
                if (state->timer < params->wait[0]) {
                    state->phase = 0;
                    state->timer = params->wait[0] - state->timer;
                    func_10E2E0(object, object->mode, 1);
                } else {
                    state->timer -= params->wait[0];
                    state->phase = 0;
                    state->timer = params->duration[0] - state->timer;
                    func_10E2E0(object, object->mode, 2);
                }
            }
        }
        for (i = 0; i < 2; ++i) {
            float remaining = (2.0f - params->rise_fraction[i]) - params->fall_fraction[i];

            state->scale[i] = 2.0f / (params->duration[i] * remaining);
            state->rise_rate[i] = state->scale[i] / (params->duration[i] * params->rise_fraction[i]);
            state->fall_rate[i] = -state->scale[i] / (params->duration[i] * params->fall_fraction[i]);
            state->rise_area[i] = ((state->scale[i] * 0.5f) * params->duration[i]) * params->rise_fraction[i];
            state->fall_area[i] = ((state->scale[i] * 0.5f) * params->duration[i]) * params->fall_fraction[i];
        }
    } else {
        state->phase = 2;
        func_10E2E0(object, object->mode, 1);
        state->timer = 0.0f;
    }

    node = &state->node;
    node->owner = object;
    node->kind = 2;
    node->previous = 0;
    node->next = 0;
    entry = &object->model->entries[object->index];
    if (entry->collision_c || entry->collision_a || entry->collision_b) {
        flags = (object->flags & 0x1420) | 1;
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
        if ((entry->id == 0x93C7C4C6u || entry->id == 0x7808F395u) && state->has_start) {
            object->flags |= 0x1000;
            flags |= 0x1000;
        }
        if (func_0742F0(&lo, &hi, node->owner)) {
            int pool = hi.axis.x - lo.axis.x > 8.0f || hi.axis.z - lo.axis.z > 8.0f;
            node->pool = pool;
            func_086340(&D_001812F8[pool], node, &lo, &hi, flags);
        }
    }
    if (squared_length(&object->x.axis) > 1.01f ||
        squared_length(&object->y.axis) > 1.01f ||
        squared_length(&object->z.axis) > 1.01f)
        object->flags |= 0x00800000;
    return 1;
}
