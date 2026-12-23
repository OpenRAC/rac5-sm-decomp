/* RAC5 role
 * Symbol: func_144950
 * Name: DrawBlasterShotCard
 * Kind: descriptive
 * Subsystem: Weapons / Effects
 * Confidence: medium
 * Behavior: Leaves when the view has less than eighteen vertices of room.
 *   Otherwise writes three quads that face the camera at the actor's position:
 *   a halo in the row's first color, a quad of 0.6 of that size turned about
 *   the view direction by the state's angle in the row's second color, and a
 *   white one of 0.54 of the size. Each quad is submitted with its own texture
 *   state.
 * Evidence: The corners are the position plus and minus the camera's right
 *   and up vectors scaled by the size field of the row in D_0020BB60.
 *   func_11FA90 builds a matrix from the camera's forward vector and the angle
 *   and func_121920 applies it to the four corner offsets. Each group of six
 *   vertices goes to func_095FD0 with the state words D_001F6298, D_001F629C
 *   and D_001F62A0.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x144950; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x144950 */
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
    char pad00[0x1C];
    int row;
    char pad20[0x78];
    float angle;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x18];
    State *state;
} Actor;

typedef struct {
    unsigned int halo;
    unsigned int inner;
    float size;
    char pad0C[0x3C];
} Row;

typedef struct {
    float s;
    float t;
    float q;
    float pad0C;
    float color[4];
    Vec4 position;
} Vertex;

typedef struct {
    unsigned int bits;
} ViewMask;

extern ViewMask D_001E57F4;
extern int D_001F6298;
extern int D_001F629C;
extern int D_001F62A0;
extern const int D_001FF878[];
extern const Row D_0020BB60[];
extern Vertex *D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];

extern void func_11FA90(Matrix *out, const Vec4 *axis, float angle);
extern void func_121920(Vec4 *out, const Matrix *matrix, const Vec4 *in);
extern int func_095FD0(Vertex *vertices, int count, int state, int d, int e, int f, unsigned int view);

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SubScale(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = (a->x - b->x) * s;
    out->y = (a->y - b->y) * s;
    out->z = (a->z - b->z) * s;
}

static __inline__ float Channel(unsigned int color, unsigned int mask, int shift)
{
    return ((color & mask) >> shift) * 0.5f;
}

static __inline__ Vertex *At(Vertex *vertices, int index)
{
    return &vertices[index];
}

static __inline__ void SetVertex(Vertex *vertex, float s, float t, unsigned int color, const Vec4 *position)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
    vertex->color[0] = Channel(color, 0xFF, 0);
    vertex->color[1] = Channel(color, 0xFF00, 8);
    vertex->color[2] = Channel(color, 0xFF0000, 16);
    vertex->color[3] = Channel(color, 0xFF000000, 24);
    vertex->position.x = position->x;
    vertex->position.y = position->y;
    vertex->position.z = position->z;
    vertex->position.w = 1.0f;
}

#define SET_VERTEX(vertex, s, t, color, position) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 208 bytes longer */ \
        SetVertex(vertex, s, t, color, position); \
    } while (0)

/* Six vertices of a strip: the first and the last corner are written twice. */
static __inline__ void SetQuad(Vertex *out, float first, float last, unsigned int color, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d)
{
    SET_VERTEX(out, first, 0.0f, color, a);
    SET_VERTEX(At(out, 1), first, 0.0f, color, a);
    SET_VERTEX(At(out, 2), first, 1.0f, color, b);
    SET_VERTEX(At(out, 3), last, 0.0f, color, c);
    SET_VERTEX(At(out, 4), last, 1.0f, color, d);
    SET_VERTEX(At(out, 5), last, 1.0f, color, d);
}

static __inline__ void Submit(int count, int state)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E57F4.bits & (1 << view)) {
            Vertex *vertices = D_002884C8[view];
            int size;

            D_002884E8[view] = 0;
            D_002884F0[view] = 0;
            D_002884F8[view] = -1;
            size = count * D_001FF878[(state >> 2) & 15];
            D_002884C8[view] = (Vertex *)((char *)vertices + size);
            D_002884D0[view] -= size;
            func_095FD0(vertices, count, state, 0, 0, 0, view);
        }
    }
}

void func_144950(Actor *actor, const Actor *camera, int view)
{
    State *state = actor->state;
    unsigned int halo = D_0020BB60[state->row].halo | 0xC8000000;
    unsigned int inner = D_0020BB60[state->row].inner | 0xFF000000;
    Vec4 center;
    Vec4 right;
    Vec4 up;
    Vec4 a;
    Vec4 b;
    Vec4 c;
    Vec4 d;
    Vec4 offset_a;
    Vec4 offset_b;
    Vec4 offset_c;
    Vec4 offset_d;
    Vec4 turned_a;
    Vec4 turned_b;
    Vec4 turned_c;
    Vec4 turned_d;
    Matrix matrix;
    Vertex *vertex;
    Vertex *out;
    float first;
    float last;
    unsigned int white = 0xFFFFFFFF;

    if (D_002884D0[view] < 18 * (int)sizeof(Vertex))
        return;
    D_001E57F4.bits = 1 << view;
    vertex = D_002884C8[view];
    out = vertex;
    first = 0.0f;
    last = 1.0f;
    Copy(&center, &actor->position);
    Scale(&right, &camera->right, D_0020BB60[state->row].size);
    Scale(&up, &camera->up, D_0020BB60[state->row].size);
    b.x = center.x + up.x - right.x;
    b.y = center.y + up.y - right.y;
    b.z = center.z + up.z - right.z;
    d.x = center.x - up.x - right.x;
    d.y = center.y - up.y - right.y;
    d.z = center.z - up.z - right.z;
    a.x = center.x + up.x + right.x;
    a.y = center.y + up.y + right.y;
    a.z = center.z + up.z + right.z;
    c.x = center.x - up.x + right.x;
    c.y = center.y - up.y + right.y;
    c.z = center.z - up.z + right.z;
    SetQuad(out, first, last, halo, &a, &b, &c, &d);
    vertex = out + 6;
    Submit(6, D_001F6298);
    SubScale(&offset_a, &a, &center, 0.6f);
    SubScale(&offset_b, &b, &center, 0.6f);
    SubScale(&offset_c, &c, &center, 0.6f);
    SubScale(&offset_d, &d, &center, 0.6f);
    func_11FA90(&matrix, &camera->forward, state->angle);
    func_121920(&turned_a, &matrix, &offset_a);
    func_121920(&turned_b, &matrix, &offset_b);
    func_121920(&turned_c, &matrix, &offset_c);
    func_121920(&turned_d, &matrix, &offset_d);
    Add(&a, &center, &turned_a);
    Add(&b, &center, &turned_b);
    Add(&c, &center, &turned_c);
    Add(&d, &center, &turned_d);
    out = vertex;
    SetQuad(out, first, last, inner, &a, &b, &c, &d);
    vertex = out + 6;
    Submit(6, D_001F629C);
    Scale(&offset_a, &offset_a, 0.9f);
    Add(&a, &center, &offset_a);
    Scale(&offset_b, &offset_b, 0.9f);
    Add(&b, &center, &offset_b);
    Scale(&offset_c, &offset_c, 0.9f);
    Add(&c, &center, &offset_c);
    Scale(&offset_d, &offset_d, 0.9f);
    Add(&d, &center, &offset_d);
    out = vertex;
    SetQuad(out, first, last, white, &a, &b, &c, &d);
    Submit(6, D_001F62A0);
}
