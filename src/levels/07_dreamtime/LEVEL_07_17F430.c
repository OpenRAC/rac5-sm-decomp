/* RAC5 role
 * Symbol: func_17F430
 * Name: DrawFlyingCarStrip
 * Kind: descriptive
 * Subsystem: Flying car / Effect geometry
 * Confidence: high
 * Behavior: Advances a phase of the car state by a speed from its parameters
 *   and wraps it to plus or minus pi. It then reserves six vertices for the
 *   texture named in the state and returns if there is no room. Otherwise it
 *   swings an angle with the sine of the phase, places a point of the car in
 *   the world and writes two joined quads that open to both sides of that
 *   point, with the car's color when bit 0x40 of its flags is set and white
 *   otherwise.
 * Evidence: FlyingCar::update at 0x180660 calls it when a byte of the
 *   parameters is set. func_128E80 transforms the parameter offset by the car
 *   matrix and func_09A950 queues the vertices of the draw buffer at
 *   D_002B1F08. Whether the strip shows an exhaust, a light or a wing is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x17F430; one complete USA placement
 */

/* LEVEL_07.REL:0x17F430 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float r;
    float g;
    float b;
    float a;
} Color;

typedef struct {
    float u;
    float v;
    float q;
    float unused_0C;
    Color color;
    Vec3 position;
    float w;
} Vertex;

typedef struct {
    unsigned char pad_00[0x5C];
    float length;
    float width;
    Vec3 offset;
    float speed;
    float range;
} Parameters;

typedef struct {
    unsigned char pad_00[0x5C];
    float phase;
    int field_60;
    unsigned char point_index;
    int texture;
} State;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
} Matrix;

typedef struct {
    Matrix matrix;
    unsigned char pad_40[0x14];
    Parameters *parameters;
    State *state;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned int color;
} Actor;

extern int D_00225678[];
extern int D_002256A0[];
extern int D_002B1F08[];
extern int D_002B1F10[];
extern int D_002B1F28[];
extern int D_002B1F30[];
extern int D_002B1F38[];

extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern float fmodf(float x, float y);
extern int func_09A950(int vertices, int count, int state, int kind, int e, void *mesh, unsigned int view);
extern void func_128E80(Vec3 *out, const Matrix *matrix, const Vec3 *in);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static inline Vertex *Allocate(int count, int format)
{
    int mask = D_002256A0[(format >> 2) & 15] - 1;
    int start = D_002B1F08[0];
    int address = (start + mask) & ~mask;
    int space = D_002B1F10[0] - (address - start);
    int size = count * D_00225678[(format >> 2) & 15];

    if (space < size)
        return 0;
    D_002B1F38[0] = -1;
    D_002B1F10[0] = space - size;
    D_002B1F08[0] = address + size;
    D_002B1F28[0] = 0;
    D_002B1F30[0] = 0;
    if (!func_09A950(address, count, format, 0, 0, 0, 0))
        return 0;
    return (Vertex *)address;
}

static inline void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = Sqrt(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

/* Writes one vertex of the strip. */
#define PUT_VERTEX(slot, tu, tv, tint, px, py, pz) \
    do { \
        Vertex *vertex = (slot); \
        vertex->u = (tu); \
        vertex->v = (tv); \
        vertex->q = 1.0f; \
        vertex->color.r = ((tint) & 0xFF) * 0.5f; \
        vertex->color.g = (((tint) & 0xFF00) >> 8) * 0.5f; \
        vertex->color.b = (((tint) & 0xFF0000) >> 16) * 0.5f; \
        vertex->color.a = (((tint) & 0xFF000000) >> 24) * 0.5f; \
        vertex->position.x = (px); \
        vertex->position.y = (py); \
        vertex->position.z = (pz); \
        vertex->w = 1.0f; \
    } while (0)

void func_17F430(Actor *actor)
{
    Parameters *parameters = actor->parameters;
    State *state = actor->state;
    Vertex *vertices;
    Vec3 center;
    float range;
    float length;
    float width;
    float angle;
    float sine;
    float cosine;
    float side;
    float lift;
    float side_x, side_y, side_z;
    float up_x, up_y, up_z;
    float forward_x, forward_y, forward_z;
    float right_x, right_y, right_z;
    float left_x, left_y, left_z;
    unsigned int color;

    state->phase += parameters->speed * 6.2831855f * (1.0f / 30.0f);
    state->phase = WrapAngle(state->phase);
    vertices = Allocate(6, (state->texture << 16) | 0x500070E1);
    if (!vertices)
        return;
    range = parameters->range * 3.1415927f / 180.0f;
    length = parameters->length;
    width = parameters->width;
    angle = range * sinf(state->phase);
    SinCos(angle, &sine, &cosine);
    lift = sine * width;
    side = cosine * width;
    func_128E80(&center, &actor->matrix, &parameters->offset);
    side_x = side * actor->matrix.right.x;
    side_y = side * actor->matrix.right.y;
    side_z = side * actor->matrix.right.z;
    up_x = lift * actor->matrix.up.x;
    up_y = lift * actor->matrix.up.y;
    up_z = lift * actor->matrix.up.z;
    left_x = up_x - side_x;
    left_y = up_y - side_y;
    left_z = up_z - side_z;
    right_x = up_x + side_x;
    right_y = up_y + side_y;
    right_z = up_z + side_z;
    forward_x = length * actor->matrix.forward.x;
    forward_y = length * actor->matrix.forward.y;
    forward_z = length * actor->matrix.forward.z;
    color = 0xFFFFFFFF;
    if (actor->flags & 0x40)
        color = actor->color;
    PUT_VERTEX(&vertices[0], 1.0f, 1.0f, color, center.x - forward_x + left_x, center.y - forward_y + left_y, center.z - forward_z + left_z);
    PUT_VERTEX(&vertices[1], 1.0f, 0.0f, color, center.x + forward_x + left_x, center.y + forward_y + left_y, center.z + forward_z + left_z);
    PUT_VERTEX(&vertices[2], 0.0f, 1.0f, color, center.x - forward_x, center.y - forward_y, center.z - forward_z);
    PUT_VERTEX(&vertices[3], 0.0f, 0.0f, color, center.x + forward_x, center.y + forward_y, center.z + forward_z);
    PUT_VERTEX(&vertices[4], 1.0f, 1.0f, color, center.x - forward_x + right_x, center.y - forward_y + right_y, center.z - forward_z + right_z);
    PUT_VERTEX(&vertices[5], 1.0f, 0.0f, color, center.x + forward_x + right_x, center.y + forward_y + right_y, center.z + forward_z + right_z);
}
