/* RAC5 role
 * Symbol: func_117000
 * Name: AirRaceSpeedSurface::activate
 * Kind: recovered
 * Subsystem: Moby / Air race speed surface
 * Confidence: high
 * Behavior: Activates a speed surface. It returns -1 when the channel of its
 *   configuration is not enabled. Otherwise it limits the column and row
 *   counts to 1 through 8, takes or allocates the vertex grid and the border
 *   points, builds the inverse, lower and upper frames, casts a ray down for
 *   each vertex to lay the surface on the ground, places the border points and
 *   stores the distances between neighbours. It then computes the scroll
 *   speeds, starts four phases at random values, updates the surface and
 *   returns 1, or 0 when an allocation fails.
 * Evidence: The worklist gives the boot name AirRaceSpeedSurface::activate;
 *   the layout of the state agrees with the siblings LEVEL_22_117F90, 117E28
 *   and 118610, and D_00166490 and D_0016648C are the pointer tables allocated
 *   by the class initialiser LEVEL_22_117BA8. The purpose of the two model
 *   name hashes that set the slow flag is inferred from the sign change of the
 *   vertex field.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x118268
 */

/* LEVEL_22.REL:0x118268 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
} Uv;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    float f00;
    float side;
    float f08;
    char pad0C[0x10];
    float ground;
    Vec3 position;
    float f2C;
} Vertex;

typedef struct {
    Vec3 position;
    float next;
    float previous;
    char pad14[0x0C];
} BorderPoint;

typedef struct {
    u8 channel;
    u8 columns;
    u8 rows;
} SurfaceConfig;

typedef struct {
    Frame inverse;
    Frame lower;
    Frame upper;
    BorderPoint *border;
    Vertex *vertices;
    Vec3 side;
    Uv lowerScale;
    Uv upperScale;
    Uv lowerOffset;
    Uv upperOffset;
    unsigned int vertexCount;
    unsigned int borderCount;
    char pad0CC[0x18];
    float phases[4];
    char pad0F4[0x10];
    float pending;
    void *sound;
    u8 slow;
    u8 visible;
} SurfaceState;

typedef struct SpeedSurface SpeedSurface;

typedef struct {
    char pad00[0x20];
    unsigned int name;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[4];
    SpeedSurface *instances;
} Model;

struct SpeedSurface {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    u8 entry;
    u8 mode;
    char pad46[0x0E];
    SurfaceConfig *config;
    SurfaceState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct {
    char data[0x20];
} Contact;

extern Vertex **D_0016648C[1];
extern BorderPoint **D_00166490[1];
extern char D_00178DF0[];

extern int rand(void);
extern float sqrtf(float x);
extern int func_01C3D0(float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_08D5E8(Vertex *vertices, unsigned int count, int columns, int rows);
extern void *func_0EB458(int align, int size, int zero, char *file, int line);
extern void func_0FE198(Vec3 *out, Frame *frame, Vec3 *in);
extern void func_0FE788(Frame *out, Frame *in, int unused);
extern void func_0FFB18(Frame *out, Frame *in, int unused, float x, float y, float z);
extern void func_0FFBB0(Frame *out, SpeedSurface *in, int unused, float x, float y, float z);
extern void func_117E28(SpeedSurface *surface);
extern void func_118610(SpeedSurface *surface);
extern u8 func_11A580(SpeedSurface *surface, u8 vertex);
extern int func_1312C8(unsigned int channel);

static __inline__ const u8 *Clamp(const u8 *value, const u8 *low, const u8 *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ u8 ClampSize(const u8 *value, u8 *low, u8 *high)
{
    *low = 1;
    *high = 8;
    return *Clamp(value, low, high);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float one = 1.0f;
        float scale = one / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;
    float square = x * x + y * y + z * z;

    return sqrtf(square);
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ Vertex *GetVertices(SurfaceState *state, int index, unsigned int size)
{
    Vertex **slot = &D_0016648C[0][index];

    if (*slot == 0)
        *slot = state->vertices = func_0EB458(16, size, 0, D_00178DF0, 0x14C);
    else
        state->vertices = *slot;
    return state->vertices;
}

static __inline__ BorderPoint *GetBorder(SurfaceState *state, int index, unsigned int size)
{
    BorderPoint **slot = &D_00166490[0][index];

    if (*slot == 0)
        *slot = state->border = func_0EB458(16, size, 0, D_00178DF0, 0x15E);
    else
        state->border = *slot;
    return state->border;
}

static __inline__ BorderPoint *MakeBorder(SurfaceConfig *config, SurfaceState *state, int index)
{
    state->borderCount = (config->columns + config->rows) * 2;
    return GetBorder(state, index, state->borderCount * sizeof(BorderPoint));
}

int func_117000(SpeedSurface *surface)
{
    SurfaceConfig *config = surface->config;
    SurfaceState *state = surface->state;
    Frame frame;
    Contact contact;
    Vec3 down;
    Vec3 point;
    u8 fewestColumns;
    u8 mostColumns;
    u8 fewestRows;
    u8 mostRows;
    float distance;
    float height;
    float reach;
    unsigned int name;
    int index;
    u8 i;

    if (!func_1312C8(config->channel))
        return -1;
    config->columns = ClampSize(&config->columns, &fewestColumns, &mostColumns);
    config->rows = ClampSize(&config->rows, &fewestRows, &mostRows);
    name = surface->model->entries[surface->entry].name;
    state->slow = name == 0x6B9788AF || name == 0xBA3034BA;
    state->visible = 0;

    state->vertexCount = (config->columns + 1) * config->rows * 2;
    index = surface - surface->model->instances;
    if (!GetVertices(state, index, state->vertexCount * sizeof(Vertex)) || !MakeBorder(config, state, index))
        return 0;
    func_08D5E8(state->vertices, state->vertexCount, config->columns, config->rows);
    func_0FFBB0(&frame, surface, 0, 0.5f, 0.5f, 0.5f);
    Copy(&frame.position, &surface->position);
    func_0FE788(&state->inverse, &frame, 0);
    Copy(&state->lower.right, &frame.right);
    Copy(&state->lower.up, &frame.up);
    Normalize(&state->lower.up);
    Copy(&state->lower.forward, &frame.forward);
    Copy(&state->lower.position, &surface->position);
    func_0FFB18(&state->upper, &state->lower, 0, 1.0f, 1.0f, 1.0f);
    Copy(&state->upper.position, &surface->position);

    height = Length(&frame.up);
    reach = Length(&frame.up) * 2.0f;
    Negate(&down, &state->lower.up);
    for (i = 0; i < state->vertexCount; i++) {
        u8 slot;

        Copy(&point, &state->vertices[i].position);
        point.y = height;
        func_0FE198(&point, &state->lower, &point);
        if (func_01C3D0(&distance, &contact, &point, &down, reach, 0x78, 0, 0))
            state->vertices[i].position.y = height - distance;
        else
            state->vertices[i].ground = 0.0f;
        slot = func_11A580(surface, i);
        if (slot != 0xFF) {
            Copy(&point, &state->vertices[i].position);
            func_0FE198(&point, &state->lower, &point);
            Copy(&state->border[slot].position, &point);
        }
        if (state->slow)
            state->vertices[i].side = -state->vertices[i].side;
    }
    state->lower.position.y += 0.4f;
    state->upper.position.y += 0.2f;
    for (i = 0; i < state->borderCount; i++) {
        u8 next = (i + 1) % state->borderCount;
        float length = Distance(&state->border[i].position, &state->border[next].position);

        state->border[i].next = length;
        state->border[next].previous = length;
    }
    func_117E28(surface);
    state->lowerOffset.u = 0.0f;
    state->upperOffset.u = 0.0f;
    state->phases[0] = RandomRange(0.0f, 10.0f);
    state->phases[1] = RandomRange(0.0f, 6.5f);
    state->phases[2] = RandomRange(0.0f, 32.5f);
    state->phases[3] = RandomRange(0.0f, (18.0f / STEP));
    state->pending = 0.0f;
    state->sound = 0;
    surface->flags |= 0x20;
    func_118610(surface);
    surface->mode = 1;
    return 1;
}
