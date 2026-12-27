/* RAC5 role
 * Symbol: func_139FA0
 * Name: AirRacePickupBoost_Activate
 * Kind: descriptive
 * Subsystem: Skyboard race / Boost pickup
 * Confidence: high
 * Behavior: Prepares a boost pickup of the air race. It returns -1 when the
 *   pickup does not belong to the current group and 0 when the class has no
 *   points. Otherwise it takes the vertex buffer of the pickup, fills it as a
 *   five by five grid, and tests the ground below: with no ground within 4
 *   units it marks the pickup as airborne, else it builds an outer and an
 *   inner frame on the ground and gives each of the 60 vertices a height and a
 *   state from ray tests. It then draws three random start times, resets the
 *   arc between the pickup and the board of the player, scales the axes of the
 *   pickup to length 2, enters state 1 and returns 1.
 * Evidence: The class table names this slot AirRacePickupBoost::activate.
 *   func_17DFA8 tests the group bit, func_101F18 allocates the buffer that
 *   D_001DA840 keeps per instance, func_094FC8 fills the grid, func_01F0E8
 *   casts the rays and func_13AF78 enters the state. The meaning of the tables
 *   D_001DA5E0 and D_001DA620, read here as the inner and the paired vertex of
 *   each vertex, and of the arc settings is inferred from their use.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x13B220
 */

/* LEVEL_23.REL:0x13B220 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    char pad_00[0x20];
    Vec3 position;
    float w;
} Vertex;

typedef struct {
    u8 channel;
} PickupConfig;

typedef struct Pickup Pickup;

/* The arc drawn between the pickup and the player. */
typedef struct {
    Vec3 *axes;
    void **anchors;
    int count;
    float width_start;
    float width_end;
    float arc;
    float phase;
    float scale_x;
    float scale_y;
    float offset;
    float turn;
    u8 active;
    char pad_2D[0xB];
    const void *data;
} Arc;

typedef struct {
    Arc arc;
    Vec3 axes[2];
    void *anchors[2];
    Vertex *vertices;
    u8 states[60];
    Frame outer;
    Frame inner;
    float delays[3];
    float glow;
    u8 visible;
    u8 airborne;
    char pad_10E[2];
    int message;
    float timer;
} PickupState;

typedef struct {
    char pad_00[0xC];
    Pickup *instances;
} Model;

struct Pickup {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    Model *model;
    u8 entry;
    u8 mode;
    char pad_46[0xE];
    PickupConfig *config;
    PickupState *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x18];
};

typedef struct {
    char data[0x20];
} Contact;

typedef struct {
    void *items[32];
    int count;
    float angles[60];
    float lengths[60];
    unsigned int colors[60];
    float phase;
    unsigned int setup_a;
    unsigned int setup_b;
    int points;
} ClassData;

typedef struct {
    char pad_00[0x59C];
    void *board;
} Player;

extern ClassData D_00363098;
extern Player D_002025C0;
extern Vec3 D_001EB008;
extern struct {
    Vertex **list;
} D_001DA840;
extern u8 D_001DA5E0[60];
extern u8 D_001DA620[60];
extern const char D_001DA848[];
extern char D_001EF808[];

extern int rand(void);
extern float sqrtf(float x);
extern int func_01F0E8(float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_094FC8(Vertex *vertices, unsigned int count, int columns, int rows);
extern void *func_101F18(int align, int size, int zero, char *file, int line);
extern void func_116C90(Vec3 *out, Frame *frame, Vec3 *in);
extern void func_13AF78(Pickup *pickup, int from, int to);
extern int func_17DFA8(unsigned int channel);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Rescale(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = length / Sqrt(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void ScaleTo(Vec3 *out, const Vec3 *in, float length)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale = length / Sqrt(square);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ Vertex *GetVertices(PickupState *state, int index, unsigned int size)
{
    Vertex **slot = &D_001DA840.list[index];

    if (*slot == 0)
        *slot = state->vertices = func_101F18(16, size, 0, D_001EF808, 0x1A6);
    else
        state->vertices = *slot;
    return state->vertices;
}

int func_139FA0(Pickup *pickup)
{
    PickupConfig *config = pickup->config;
    PickupState *state = pickup->state;
    Player *player = &D_002025C0;
    Contact contact;
    Vec3 down;
    Vec3 origin;
    Vec3 edge;
    Vec3 base;
    Vec3 direction;
    float distance;
    u8 i;

    if (!func_17DFA8(config->channel))
        return -1;
    if (D_00363098.points <= 0)
        return 0;
    GetVertices(state, pickup - pickup->model->instances, D_00363098.points * sizeof(Vertex));
    func_094FC8(state->vertices, D_00363098.points, 5, 5);
    Copy(&origin, &pickup->position);
    origin.y += 2.0f;
    Set(&down, 0.0f, -1.0f, 0.0f);
    state->airborne = func_01F0E8(&distance, &contact, &origin, &down, 4.0f, 0x68, 0, 0) ^ 1;
    if (state->airborne) {
        for (i = 0; i < 60; i++)
            state->states[i] = 1;
    } else {
        Copy(&state->outer.up, &D_001EB008);
        Cross(&state->outer.forward, &pickup->right, &state->outer.up);
        Cross(&state->outer.right, &state->outer.up, &state->outer.forward);
        Rescale(&state->outer.forward, 5.0f);
        Rescale(&state->outer.right, 5.0f);
        Copy(&state->outer.position, &pickup->position);
        ScaleTo(&state->inner.forward, &state->outer.forward, 4.0f);
        ScaleTo(&state->inner.right, &state->outer.right, 4.0f);
        Copy(&state->inner.up, &D_001EB008);
        Copy(&state->inner.position, &state->outer.position);
        state->inner.position.y += 0.2f;
        for (i = 0; i < 60; i++)
            state->states[i] = 2;
        for (i = 0; i < 60;) {
            if (state->states[i] == 2) {
                int current = i;
                int next;
                int other;
                int found = 0;
                int clear;
                float length;
                float reach;

                do {
                    next = D_001DA5E0[current];
                    if (next == current) {
                        Copy(&base, &pickup->position);
                        found = 1;
                    } else if (state->states[next] != 2) {
                        Copy(&base, &state->vertices[next].position);
                        found = 1;
                        func_116C90(&base, &state->outer, &base);
                    } else {
                        current = next;
                    }
                } while (!found);
                other = D_001DA620[current];
                Copy(&edge, &state->vertices[current].position);
                func_116C90(&edge, &state->outer, &edge);
                clear = 0;
                edge.y = base.y + 2.0f;
                Subtract(&direction, &edge, &base);
                length = Length(&direction);
                reach = length;
                Normalize(&direction);
                if (!func_01F0E8(&distance, &contact, &base, &direction, length, 0x68, 0, 0)) {
                    reach = 4.0f;
                    clear = 1;
                }
                if (!clear) {
                    edge.y = base.y;
                    Subtract(&direction, &edge, &base);
                    length = Length(&direction);
                    reach = length;
                    Normalize(&direction);
                    if (!func_01F0E8(&distance, &contact, &base, &direction, length, 0x68, 0, 0)) {
                        reach = 2.0f;
                        clear = 1;
                    }
                }
                if (!clear) {
                    state->states[current] = 0;
                    state->vertices[current].position.y = base.y - pickup->position.y;
                    if (other != current) {
                        state->states[other] = 0;
                        state->vertices[other].position.y = base.y - pickup->position.y;
                    }
                    if (next != current) {
                        state->states[next] = 0;
                        state->states[D_001DA620[next]] = 0;
                    }
                } else if (func_01F0E8(&distance, &contact, &edge, &down, reach, 0x68, 0, 0)) {
                    state->states[current] = 1;
                    state->vertices[current].position.y = edge.y - distance + 0.2f - pickup->position.y;
                    if (other != current) {
                        state->states[other] = 1;
                        state->vertices[other].position.y = state->vertices[current].position.y;
                    }
                } else {
                    state->states[current] = 0;
                    state->vertices[current].position.y = base.y - pickup->position.y;
                    if (other != current) {
                        state->states[other] = 0;
                        state->vertices[other].position.y = base.y - pickup->position.y;
                    }
                    if (next != current) {
                        state->states[next] = 0;
                        state->states[D_001DA620[next]] = 0;
                    }
                }
                if (i == current)
                    i++;
            } else {
                i++;
            }
        }
    }
    state->delays[0] = RandomRange(0.0f, 16.675f);
    state->delays[1] = RandomRange(0.0f, 54.000004f);
    state->delays[2] = RandomRange(0.0f, 54.000004f);
    state->visible = 0;
    state->arc.axes = state->axes;
    state->arc.anchors = state->anchors;
    state->anchors[0] = pickup;
    state->anchors[1] = player->board;
    Set(&state->axes[0], 0.0f, 1.0f, 0.0f);
    Set(&state->axes[1], 0.0f, 1.0f, 0.0f);
    state->arc.count = 2;
    state->arc.width_start = 0.2f;
    state->arc.width_end = 0.4f;
    state->arc.arc = 1.2566371f;
    state->arc.phase = 1.5707964f;
    state->arc.scale_x = (0.6666667f * STEP);
    state->arc.scale_y = (0.6666667f * STEP);
    state->arc.offset = 0.0f;
    state->arc.turn = 3.1415927f;
    state->arc.active = 0;
    state->arc.data = D_001DA848;
    state->message = 0;
    state->timer = 0.0f;
    state->glow = 0.0f;
    Rescale(&pickup->right, 2.0f);
    Rescale(&pickup->up, 2.0f);
    Rescale(&pickup->forward, 2.0f);
    func_13AF78(pickup, pickup->mode, 1);
    pickup->flags |= 0x40;
    return 1;
}
