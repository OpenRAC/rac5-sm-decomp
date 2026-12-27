/* RAC5 role
 * Symbol: func_1CAB90
 * Name: DrawShockRocketTrail
 * Kind: descriptive
 * Subsystem: Weapons / Shock rocket
 * Confidence: high
 * Behavior: Draws the trail behind a shock rocket as two flat strips that
 *   face the camera: a wide tinted strip three units long and a narrow white
 *   strip two and a half units long. Both fade out at the far end and share a
 *   texture position that scrolls and wraps between zero and one. It does
 *   nothing when fewer than twelve vertices are left in the buffer.
 * Evidence: The exact LEVEL_01_1ABE48, the update of the rocket, calls it
 *   with the rocket object. func_0011D8 gives the camera matrix, D_002B3B08
 *   and D_002B3B10 are the vertex pointer and the space left, and func_09F040
 *   submits six vertices with the states D_0021DD58 and D_0021DD5C.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1CC080
 */

/* LEVEL_02.REL:0x1CC080 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    char pad00[0x38];
    float scroll;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
} Object;

extern int D_00204098;
extern struct {
    unsigned int mask;
} D_0020B434;
extern unsigned int D_0021DD58;
extern unsigned int D_0021DD5C;
extern int D_002258F8[];
extern Matrix D_0022CD40;
extern int D_002B3B08[];
extern int D_002B3B10[];
extern int D_002B3B28[];
extern int D_002B3B30[];
extern int D_002B3B38[];

extern float sqrtf(float x);
extern Matrix *func_0011D8(void);
extern int func_09F040(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(Vec3 *out, float k, const Vec3 *v)
{
    Set(out, k * v->x, k * v->y, k * v->z);
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float square = LengthSquared(v);

    if (!(square < 2.384185791015625e-07f))
        Scale(out, length / Sqrt(square), v);
}

static __inline__ void Resize(Vec3 *out, const Vec3 *v, float length)
{
    Scale(out, length / Sqrt(LengthSquared(v)), v);
}

static __inline__ void Wrap(float *value)
{
    if (*value < 0.0f)
        *value += 1.0f;
    else if (*value > 1.0f)
        *value -= 1.0f;
}

static __inline__ void Submit(int count, unsigned int state)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0020B434.mask & (1 << view)) {
            int start = D_002B3B08[view];
            int size;

            D_002B3B28[view] = 0;
            D_002B3B30[view] = 0;
            D_002B3B38[view] = -1;
            size = count * D_002258F8[(state >> 2) & 0xF];
            D_002B3B08[view] += size;
            D_002B3B10[view] -= size;
            func_09F040(start, count, state, 0, 0, 0, view);
        }
    }
}

#define SET_VERTEX(vertex, coord_s, coord_t, color, position) \
    do { \
        Vertex *dst = (vertex); \
 \
        dst->s = (coord_s); \
        dst->t = (coord_t); \
        dst->q = 1.0f; \
        dst->r = ((color) & 0xFF) * 0.5f; \
        dst->g = (((color) & 0xFF00) >> 8) * 0.5f; \
        dst->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
        dst->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        dst->x = (position).x; \
        dst->y = (position).y; \
        dst->z = (position).z; \
        dst->w = 1.0f; \
    } while (0)

static __inline__ Matrix *GetCamera(void)
{
    return func_0011D8() ? func_0011D8() : &D_0022CD40;
}

void func_1CAB90(Object *object)
{
    State *state = object->state;
    Vec3 side;
    Vec3 half;
    Vec3 frontRight;
    Vec3 frontLeft;
    Vec3 backRight;
    Vec3 backLeft;
    Vec3 tail;
    Vertex *vertices;
    Matrix *camera;
    float scroll;
    float near_s;
    float far_s;
    unsigned int near_color;
    unsigned int far_color;

    if (D_002B3B10[D_00204098] < 0x240)
        return;
    vertices = (Vertex *)D_002B3B08[D_00204098];
    camera = GetCamera();
    scroll = state->scroll;
    Cross(&side, (Vec3 *)&camera->forward, (Vec3 *)&object->matrix.forward);
    if (LengthSquared(&side) < 2.384185791015625e-07f)
        Copy(&side, (Vec3 *)&object->matrix.up);
    Resize(&half, &side, 0.7f);
    Add(&frontRight, (Vec3 *)&object->matrix.position, &half);
    Subtract(&frontLeft, (Vec3 *)&object->matrix.position, &half);
    Resize(&tail, (Vec3 *)&object->matrix.forward, -3.0f);
    Add(&tail, &tail, (Vec3 *)&object->matrix.position);
    Add(&backRight, &tail, &half);
    Subtract(&backLeft, &tail, &half);
    near_s = scroll + 0.0f;
    far_s = scroll + 1.0f;
    near_color = 0xFFFF8080;
    far_color = 0x00FF8080;
    SET_VERTEX(&vertices[0], near_s, 0.0f, near_color, frontRight);
    SET_VERTEX(&vertices[1], near_s, 0.0f, near_color, frontRight);
    SET_VERTEX(&vertices[2], near_s, 1.0f, near_color, frontLeft);
    SET_VERTEX(&vertices[3], far_s, 0.0f, far_color, backRight);
    SET_VERTEX(&vertices[4], far_s, 1.0f, far_color, backLeft);
    SET_VERTEX(&vertices[5], far_s, 1.0f, far_color, backLeft);
    state->scroll += -(0.20000001788139343f * STEP);
    Wrap(&state->scroll);
    Submit(6, D_0021DD58);
    vertices += 6;

    SetLength(&half, &side, 0.2f);
    Add(&frontRight, (Vec3 *)&object->matrix.position, &half);
    Subtract(&frontLeft, (Vec3 *)&object->matrix.position, &half);
    SetLength(&tail, (Vec3 *)&object->matrix.forward, -2.5f);
    Add(&tail, &tail, (Vec3 *)&object->matrix.position);
    Add(&backRight, &tail, &half);
    Subtract(&backLeft, &tail, &half);
    near_color = 0xFFFFFFFF;
    far_color = 0x00FFFFFF;
    SET_VERTEX(&vertices[0], near_s, 0.0f, near_color, frontRight);
    SET_VERTEX(&vertices[1], near_s, 0.0f, near_color, frontRight);
    SET_VERTEX(&vertices[2], near_s, 1.0f, near_color, frontLeft);
    SET_VERTEX(&vertices[3], far_s, 0.0f, far_color, backRight);
    SET_VERTEX(&vertices[4], far_s, 1.0f, far_color, backLeft);
    SET_VERTEX(&vertices[5], far_s, 1.0f, far_color, backLeft);
    Submit(6, D_0021DD5C);
}
