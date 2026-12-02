/*
 * USA LEVEL_01.REL 0x13B478 through 0x13B74C (exclusive).
 * Pinned -O2 -G0 isolated link: 744 of 724 bytes by size,
 * 185 differing words, first differing word at +0x0.
 * Compare the early-return epilogue placement and the direction/distance
 * initialization with 13B750, then recheck the memset site.
 */
/* Refreshes a pursuit target, then updates its bounds in the spatial pool. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix4;

typedef struct {
    Vec3 row[4];
} Matrix43;

typedef struct Node Node;
struct Node {
    Node *next;
    unsigned char gap_04[0xb];
    unsigned char kind;
    void *source;
    Node *previous;
};

typedef struct {
    unsigned char unused[0xc];
    unsigned int field_0c, field_10, field_14;
    unsigned char gap_18[0x1c];
} Record;

typedef struct {
    unsigned char unused[4];
    Record *records;
    unsigned char gap_08[0x37];
    unsigned char field_3f;
} RecordTable;

typedef struct {
    unsigned char bytes[0x68];
} Pool;

typedef struct Actor Actor;
typedef struct {
    Node node;
    unsigned char gap_18[0x54];
    Actor *target;
    int countdown;
    Matrix4 *attachment;
    Matrix43 attachment_transform;
    Matrix43 local_transform;
    unsigned char gap_d8[8];
    unsigned int mode;
    unsigned char gap_e4[4];
    unsigned int bounds_flags;
    unsigned char gap_ec[8];
    unsigned char pending;
} State;

struct Actor {
    Matrix4 matrix;
    RecordTable *table;
    unsigned char table_index;
    unsigned char gap_45[0x13];
    State *state;
    unsigned char gap_5c[8];
    unsigned int flags;
};

typedef struct {
    float distance, alignment;
} Thresholds;

extern Pool D_0022F6F8[];
extern int func_13A340(Actor *);
extern void func_13A5B0(Actor *, int, int);
extern int func_13DF00(Actor *, State *, Vec3 *, float *);
extern const Thresholds *func_13D600(Actor *, State *);
extern void func_128570(Matrix4 *, Matrix43 *, Matrix4 *);
extern void func_123BA8(Vec3 *, Vec4 *);
extern int func_081D90(void *, void *, void *);
extern void func_095570(Pool *, Node *, Vec4 *, Vec4 *, unsigned int);
extern void *memset(void *, int, unsigned int);

static __inline__ void unlink_node(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

void func_13B478(Actor *actor)
{
    State *state = actor->state;
    Vec3 direction;
    float distance;
    const Thresholds *limits;
    const Vec4 *forward;
    Vec4 lower, upper;
    Record *record;
    unsigned int flags;
    int kind;

    if (state->target && (state->target->flags & 0x40e))
        state->target = 0;
    if (!state->target) {
        func_13A5B0(actor, (unsigned char)func_13A340(actor), 0);
        return;
    }

    memset(&direction, 0, sizeof(direction));
    distance = 0.0f;
    func_13DF00(actor, state, &direction, &distance);
    state->countdown = (int)((unsigned int)state->countdown - 1);
    if (state->countdown <= 0) {
        if (state->mode == 2) {
            func_13A5B0(actor, 5, 0);
        } else if (state->mode == 1) {
            state->pending = 1;
            limits = func_13D600(actor, state);
            forward = &actor->matrix.row[2];
            if (distance <= limits->distance &&
                limits->alignment < direction.x * forward->x +
                                    direction.y * forward->y + direction.z * forward->z)
                state->countdown = 60;
            else
                func_13A5B0(actor, (unsigned char)func_13A340(actor), 0);
        }
    }

    if (!state->attachment)
        return;
    func_128570(&actor->matrix, &state->local_transform, state->attachment);
    func_123BA8(state->attachment_transform.row, state->attachment->row);
    record = &actor->table->records[actor->table_index];
    flags = (actor->flags & 0x1420) | 1;
    if (record->field_0c)
        flags |= 0x80;
    if (record->field_10)
        flags |= 0x100;
    if (record->field_14)
        flags |= 0x200;
    if (actor->table->field_3f == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;
    flags |= state->bounds_flags;

    if (func_081D90(&lower, &upper, state->node.source)) {
        kind = 8.0f < upper.x - lower.x || 8.0f < upper.z - lower.z;
        unlink_node(&state->node);
        state->node.kind = kind;
        func_095570(&D_0022F6F8[kind], &state->node, &lower, &upper, flags);
    } else {
        unlink_node(&state->node);
    }
}
